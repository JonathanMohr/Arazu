#include "arazu/context.h"
#include "arazu/file/file.h"
#include "arazu/object/object.h"
#include "arazu/object/relocation.h"
#include "arazu/object/section.h"
#include "arazu/object/symbol.h"
#include "arazu/result.h"
#include "arazu/types.h"
#include "elf.h"
#include "internal.h"

#include <arazu/bytes/bytes.h>


static Arazu_Result Arazu_ELF_WriteSectionHeader(
    const Arazu_Context* ctx,
    Arazu_File_Device* file,
    Arazu_Bool isLittleEndian,
    Arazu_Bool is64,
    Arazu_u32 name,
    Arazu_u32 type,
    Arazu_u64 flags,
    Arazu_u64 address,
    Arazu_u64 offset,
    Arazu_u64 size,
    Arazu_u32 link,
    Arazu_u32 info,
    Arazu_u64 alignment,
    Arazu_u64 entrySize
)
{
    (void)ctx;

    Arazu_u8 buffer[ELF_SECTIONHEADER_SIZE];
    Arazu_u8* bufferPtr = buffer;

    Arazu_Write_Endian_u32(isLittleEndian, bufferPtr, name);
    Arazu_Write_Endian_u32(isLittleEndian, bufferPtr + 4, type);
    bufferPtr += 8;

    if (is64)
    {
        Arazu_Write_Endian_u64(isLittleEndian, bufferPtr, flags);
        Arazu_Write_Endian_u64(isLittleEndian, bufferPtr + 8, address);
        Arazu_Write_Endian_u64(isLittleEndian, bufferPtr + 16, offset);
        Arazu_Write_Endian_u64(isLittleEndian, bufferPtr + 24, size);
        bufferPtr += 32;
    }
    else
    {
        if (flags > 0xFFFFFFFF) return ARAZU_ERROR_INTERNAL;
        if (address > 0xFFFFFFFF) return ARAZU_ERROR_INTERNAL;
        if (offset > 0xFFFFFFFF) return ARAZU_ERROR_INTERNAL;
        if (size > 0xFFFFFFFF) return ARAZU_ERROR_INTERNAL;

        Arazu_Write_Endian_u32(isLittleEndian, bufferPtr, (Arazu_u32)flags);
        Arazu_Write_Endian_u32(isLittleEndian, bufferPtr + 4, (Arazu_u32)address);
        Arazu_Write_Endian_u32(isLittleEndian, bufferPtr + 8, (Arazu_u32)offset);
        Arazu_Write_Endian_u32(isLittleEndian, bufferPtr + 12, (Arazu_u32)size);
        bufferPtr += 16;
    }

    Arazu_Write_Endian_u32(isLittleEndian, bufferPtr, link);
    Arazu_Write_Endian_u32(isLittleEndian, bufferPtr + 4, info);
    bufferPtr += 8;

    if (is64)
    {
        Arazu_Write_Endian_u64(isLittleEndian, bufferPtr, alignment);
        Arazu_Write_Endian_u64(isLittleEndian, bufferPtr + 8, entrySize);
        bufferPtr += 16;
    }
    else
    {
        if (alignment > 0xFFFFFFFF) return ARAZU_ERROR_INTERNAL;
        if (entrySize > 0xFFFFFFFF) return ARAZU_ERROR_INTERNAL;

        Arazu_Write_Endian_u32(isLittleEndian, bufferPtr, (Arazu_u32)alignment);
        Arazu_Write_Endian_u32(isLittleEndian, bufferPtr + 4, (Arazu_u32)entrySize);
        bufferPtr += 8;
    }

    if (file->operations->write(file, buffer, (is64 == ARAZU_TRUE) ? ELF_SECTIONHEADER_SIZE_64 : ELF_SECTIONHEADER_SIZE_32) != ((is64 == ARAZU_TRUE) ? ELF_SECTIONHEADER_SIZE_64 : ELF_SECTIONHEADER_SIZE_32))
        return ARAZU_ERROR_INTERNAL;

    return ARAZU_SUCCESS;
}


Arazu_Result Arazu_ELF_WriteToFile(const Arazu_Object* object, Arazu_File_Device* file)
{
    Arazu_Result result;

    Arazu_Bool is64 = ARAZU_FALSE;
    if (object->architecture == ARAZU_ARCHITECTURE_X86_64)
        is64 = ARAZU_TRUE;

    const Arazu_Bool isLittleEndian = ARAZU_TRUE;
    const Arazu_Bool useAddend = is64;

    Arazu_Size sectionNameLengths = 1 + 8 + 8 + 10; /* null, .symtab, .strtab, .shstrtab */
    Arazu_Size symbolNameLengths = 1; /* null */

    Arazu_uValue sectionCount = 4; /* null, .symtab, .strtab, .shstrtab */

    Arazu_uValue symbolCount = 1 + object->symbolCount; /* null */
    Arazu_uValue localSymbolCount = 1; /* null */


    for (Arazu_uValue i = 0; i < object->sectionCount; i++)
    {
        const Arazu_Object_Section* section = Arazu_Object_GetConstSection(object, i);
        sectionCount++;

        const char* sectionName = object->context->stringPool.toCString(&object->context->stringPool, section->name);
        Arazu_Size sectionNameLength = 0;
        while (*sectionName)
        {
            sectionNameLength++;
            sectionName++;
        }
        sectionNameLengths += sectionNameLength + 1;

        if (section->relocationCount > 0)
        {
            sectionNameLengths += sectionNameLength + ((useAddend == ARAZU_TRUE) ? 6 : 5); /* .rela or .rel */
            sectionCount++;
        }
    }

    for (Arazu_uValue i = 0; i < object->symbolCount; i++)
    {
        const Arazu_Object_Symbol* symbol = Arazu_Object_GetConstSymbol(object, i);
        if (symbol->visibility == ARAZU_OBJECT_SYMBOL_VISIBILITY_LOCAL)
            localSymbolCount++;

        const char* symbolName = object->context->stringPool.toCString(&object->context->stringPool, symbol->name);
        while (*symbolName)
        {
            symbolNameLengths++;
            symbolName++;
        }
        symbolNameLengths++;
    }

    const Arazu_uValue shstrtabIndex = sectionCount - 1;
    const Arazu_uValue strtabIndex = sectionCount - 2;
    const Arazu_uValue symtabIndex = sectionCount - 3;

    const Arazu_Bool tooManySections = (sectionCount >= 0xFF00) ? ARAZU_TRUE : ARAZU_FALSE;
    const Arazu_Bool shstrtabIndexTooHigh = (shstrtabIndex >= 0xFF00) ? ARAZU_TRUE : ARAZU_FALSE;

    const Arazu_Size elfAlignment = 16;

    if (symtabIndex > 0xFFFFFFFF)
        return ARAZU_ERROR_INTERNAL;

    if (strtabIndex > 0xFFFFFFFF)
        return ARAZU_ERROR_INTERNAL;

    if (localSymbolCount > 0xFFFFFFFF)
        return ARAZU_ERROR_INTERNAL;



    Arazu_u8 headerBuffer[ELF_HEADER_SIZE] = {0};
    Arazu_u8* headerBufferPtr = headerBuffer;

    // Magic
    Arazu_Write_Le_u32(headerBufferPtr, ELF_HEADER_IDENT_MAGIC);

    // Class
    Arazu_Write_Endian_u8(isLittleEndian, headerBufferPtr + 4, (is64 == ARAZU_TRUE) ? ELF_HEADER_IDENT_CLASS_64 : ELF_HEADER_IDENT_CLASS_32);

    // Endianness
    Arazu_Write_Endian_u8(isLittleEndian, headerBufferPtr + 5, (isLittleEndian == ARAZU_TRUE) ? ELF_HEADER_IDENT_ENDIANNESS_LITTLE : ELF_HEADER_IDENT_ENDIANNESS_BIG);

    // Version
    Arazu_Write_Endian_u8(isLittleEndian, headerBufferPtr + 6, ELF_HEADER_IDENT_VERSION);

    // OS ABI
    Arazu_Write_Endian_u8(isLittleEndian, headerBufferPtr + 7, ELF_HEADER_IDENT_OSABI_NONE); // TODO:

    // ABI VERSION
    Arazu_Write_Endian_u8(isLittleEndian, headerBufferPtr + 8, ELF_HEADER_IDENT_ABIVERSION_UNSPECIFIED); // TODO:

    headerBufferPtr += 16;


    // Type
    Arazu_Write_Endian_u16(isLittleEndian, headerBufferPtr, ELF_HEADER_TYPE_RELOCATABLE);
    headerBufferPtr += 2;

    // Machine
    Arazu_u16 objectMachine;
    switch (object->architecture)
    {
        case ARAZU_ARCHITECTURE_X86:
            objectMachine = ELF_HEADER_MACHINE_386;
            break;

        case ARAZU_ARCHITECTURE_X86_64:
            objectMachine = ELF_HEADER_MACHINE_X86_64;
            break;

        default:
            return ARAZU_ERROR_INTERNAL;
    }
    Arazu_Write_Endian_u16(isLittleEndian, headerBufferPtr, objectMachine);
    headerBufferPtr += 2;

    // Version
    Arazu_Write_Endian_u32(isLittleEndian, headerBufferPtr, ELF_HEADER_VERSION_CURRENT);
    headerBufferPtr += 4;


    // entry point
    // program header table
    // section header table
    if (is64)
    {
        Arazu_Write_Endian_u64(isLittleEndian, headerBufferPtr, 0);
        Arazu_Write_Endian_u64(isLittleEndian, headerBufferPtr + 8, 0);
        Arazu_Write_Endian_u64(isLittleEndian, headerBufferPtr + 16, ELF_HEADER_SIZE);
        headerBufferPtr += 24;
    }
    else
    {
        Arazu_Write_Endian_u32(isLittleEndian, headerBufferPtr, 0);
        Arazu_Write_Endian_u32(isLittleEndian, headerBufferPtr + 4, 0);
        Arazu_Write_Endian_u32(isLittleEndian, headerBufferPtr + 8, ELF_HEADER_SIZE);
        headerBufferPtr += 12;
    }

    // Flags
    Arazu_Write_Endian_u32(isLittleEndian, headerBufferPtr, 0); // TODO:
    headerBufferPtr += 4;

    // Header size
    Arazu_Write_Endian_u16(isLittleEndian, headerBufferPtr, (is64 == ARAZU_TRUE) ? ELF_HEADER_SIZE_64 : ELF_HEADER_SIZE_32);
    headerBufferPtr += 2;

    // program header size
    Arazu_Write_Endian_u16(isLittleEndian, headerBufferPtr, 0); // TODO: Maybe set it
    headerBufferPtr += 2;

    // program header count
    Arazu_Write_Endian_u16(isLittleEndian, headerBufferPtr, 0);
    headerBufferPtr += 2;

    // section header size
    Arazu_Write_Endian_u16(isLittleEndian, headerBufferPtr, (is64 == ARAZU_TRUE) ? ELF_SECTIONHEADER_SIZE_64 : ELF_SECTIONHEADER_SIZE_32); // TODO: Maybe set it
    headerBufferPtr += 2;

    // section header count
    Arazu_Write_Endian_u16(isLittleEndian, headerBufferPtr, (tooManySections == ARAZU_TRUE) ? 0x0000 : (Arazu_u16)sectionCount);
    headerBufferPtr += 2;

    // section name string table index
    Arazu_Write_Endian_u16(isLittleEndian, headerBufferPtr, (shstrtabIndexTooHigh == ARAZU_TRUE) ? 0xFFFF : (Arazu_u16)shstrtabIndex);
    headerBufferPtr += 2;

    if (file->operations->write(file, headerBuffer, ELF_HEADER_SIZE) != ELF_HEADER_SIZE)
        return ARAZU_ERROR_INTERNAL;

    
    // null section header
    result = Arazu_ELF_WriteSectionHeader(
        object->context,
        file,
        isLittleEndian,
        is64,
        0,
        ELF_SECTIONHEADER_TYPE_NULL,
        0,
        0,
        0,
        (tooManySections == ARAZU_TRUE) ? sectionCount : 0,
        (shstrtabIndexTooHigh == ARAZU_TRUE) ? (Arazu_u32)shstrtabIndex : 0,
        0,
        0,
        0
    );
    if (result != ARAZU_SUCCESS) return result;


    const Arazu_Size startFileOffset = ELF_HEADER_SIZE + sectionCount * ((is64 == ARAZU_TRUE) ? ELF_SECTIONHEADER_SIZE_64 : ELF_SECTIONHEADER_SIZE_32);
    Arazu_Size currentFileOffset = startFileOffset;
    currentFileOffset = ((currentFileOffset + elfAlignment - 1) / elfAlignment) * elfAlignment;
    const Arazu_Size sectionHeaderPadding = currentFileOffset - startFileOffset;

    Arazu_Size currentSectionNameOffset = 1;
    Arazu_Size currentSectionIndex = 1;
    Arazu_uValue biggestSectionSize = 0;

    for (Arazu_uValue i = 0; i < object->sectionCount; i++)
    {
        const Arazu_Object_Section* section = Arazu_Object_GetConstSection(object, i);

        const char* sectionName = object->context->stringPool.toCString(&object->context->stringPool, section->name);
        Arazu_Size sectionNameLength = 0;
        while (*sectionName)
        {
            sectionNameLength++;
            sectionName++;
        }
        if (sectionNameLength >= 0xFFFFFFFF || currentSectionNameOffset > 0xFFFFFFFF - sectionNameLength - 1)
            return ARAZU_ERROR_INTERNAL;

        if (section->size > biggestSectionSize)
            biggestSectionSize = section->size;

        Arazu_u32 type;
        switch (section->type)
        {
            case ARAZU_OBJECT_SECTION_TYPE_INITIALIZED:
                type = ELF_SECTIONHEADER_TYPE_PROGBITS;
                break;

            case ARAZU_OBJECT_SECTION_TYPE_UNINITIALIZED:
                type = ELF_SECTIONHEADER_TYPE_NOBITS;
                break;

            default:
                return ARAZU_ERROR_INTERNAL;
        }

        Arazu_u32 flags = 0;
        if (section->flags & ARAZU_OBJECT_SECTION_FLAGS_ALLOCATED)
            flags |= ELF_SECTIONHEADER_FLAGS_ALLOC;
        if (section->flags & ARAZU_OBJECT_SECTION_FLAGS_EXECUTABLE)
            flags |= ELF_SECTIONHEADER_FLAGS_EXECINSTR;
        if (section->flags & ARAZU_OBJECT_SECTION_FLAGS_WRITABLE)
            flags |= ELF_SECTIONHEADER_FLAGS_WRITE;

        result = Arazu_ELF_WriteSectionHeader(
            object->context,
            file,
            isLittleEndian,
            is64,
            (Arazu_u32)currentSectionNameOffset,
            type,
            flags,
            0,
            currentFileOffset,
            section->size,
            0, /* TODO */
            0, /* TODO */
            section->alignment,
            0
        );
        if (result != ARAZU_SUCCESS)
            return result;

        currentSectionIndex++;

        currentFileOffset += section->size;
        currentFileOffset = ((currentFileOffset + elfAlignment - 1) / elfAlignment) * elfAlignment;

        currentSectionNameOffset += sectionNameLength + 1;

        if (section->relocationCount > 0)
        {
            const Arazu_Size nameExtra = (useAddend == ARAZU_TRUE) ? 5 : 4; /* .rela or .rel */
            const Arazu_Size entrySize = (useAddend == ARAZU_TRUE)
                                       ? ((is64 == ARAZU_TRUE) ? ELF_RELOCATION_RELA_SIZE64 : ELF_RELOCATION_RELA_SIZE32)
                                       : ((is64 == ARAZU_TRUE) ? ELF_RELOCATION_REL_SIZE64 : ELF_RELOCATION_REL_SIZE32);

            if (sectionNameLength + nameExtra >= 0xFFFFFFFF || currentSectionNameOffset > 0xFFFFFFFF - sectionNameLength - nameExtra - 1)
                return ARAZU_ERROR_INTERNAL;

            if (currentSectionIndex > 0xFFFFFFFF)
                return ARAZU_ERROR_INTERNAL; /* TODO */

            result = Arazu_ELF_WriteSectionHeader(
                object->context,
                file,
                isLittleEndian,
                is64,
                (Arazu_u32)currentSectionNameOffset,
                (useAddend == ARAZU_TRUE) ? ELF_SECTIONHEADER_TYPE_RELA : ELF_SECTIONHEADER_TYPE_REL,
                0,
                0,
                currentFileOffset,
                section->relocationCount * entrySize,
                (Arazu_u32)symtabIndex,
                (Arazu_u32)currentSectionIndex,
                4,
                entrySize
            );
            if (result != ARAZU_SUCCESS)
                return result;

            currentSectionIndex++;

            currentFileOffset += section->relocationCount * entrySize;
            currentFileOffset = ((currentFileOffset + elfAlignment - 1) / elfAlignment) * elfAlignment;

            currentSectionNameOffset += sectionNameLength + nameExtra + 1;
        }
    }

    // SYMTAB
    if (currentSectionNameOffset > 0xFFFFFFFF - 8)
        return ARAZU_ERROR_INTERNAL;

    const Arazu_Size symtabEntrySize = (is64 == ARAZU_TRUE) ? ELF_SYMTAB_ENTRY_SIZE_64 : ELF_SYMTAB_ENTRY_SIZE_32;

    result = Arazu_ELF_WriteSectionHeader(
        object->context,
        file,
        isLittleEndian,
        is64,
        (Arazu_u32)currentSectionNameOffset,
        ELF_SECTIONHEADER_TYPE_SYMTAB,
        0,
        0,
        currentFileOffset,
        symbolCount * symtabEntrySize,
        (Arazu_u32)strtabIndex,
        (Arazu_u32)localSymbolCount,
        4,
        symtabEntrySize
    );
    if (result != ARAZU_SUCCESS)
        return result;

    currentSectionNameOffset += 8;
    currentFileOffset += symbolCount * symtabEntrySize;
    currentFileOffset = ((currentFileOffset + elfAlignment - 1) / elfAlignment) * elfAlignment;

    // STRTAB
    if (currentSectionNameOffset > 0xFFFFFFFF - 8)
        return ARAZU_ERROR_INTERNAL;

    result = Arazu_ELF_WriteSectionHeader(
        object->context,
        file,
        isLittleEndian,
        is64,
        (Arazu_u32)currentSectionNameOffset,
        ELF_SECTIONHEADER_TYPE_STRTAB,
        0,
        0,
        currentFileOffset,
        symbolNameLengths,
        0,
        0,
        1,
        0
    );
    if (result != ARAZU_SUCCESS)
        return result;

    currentSectionNameOffset += 8;
    currentFileOffset += symbolNameLengths;
    currentFileOffset = ((currentFileOffset + elfAlignment - 1) / elfAlignment) * elfAlignment;

    // SHSTRTAB
    if (currentSectionNameOffset > 0xFFFFFFFF - 10)
        return ARAZU_ERROR_INTERNAL;

    result = Arazu_ELF_WriteSectionHeader(
        object->context,
        file,
        isLittleEndian,
        is64,
        (Arazu_u32)currentSectionNameOffset,
        ELF_SECTIONHEADER_TYPE_STRTAB,
        0,
        0,
        currentFileOffset,
        sectionNameLengths,
        0,
        0,
        1,
        0
    );
    if (result != ARAZU_SUCCESS)
        return result;

    currentSectionNameOffset += 10;
    currentFileOffset += sectionNameLengths;
    currentFileOffset = ((currentFileOffset + elfAlignment - 1) / elfAlignment) * elfAlignment;


    Arazu_u8 paddingBuffer[16] = {0};
    Arazu_Size paddingRemaining = sectionHeaderPadding;
    while (paddingRemaining > 0)
    {
        const Arazu_Size chunk = (sizeof(paddingBuffer) < paddingRemaining) ? sizeof(paddingBuffer) : paddingRemaining;

        if (file->operations->write(file, paddingBuffer, chunk) != chunk)
            return ARAZU_FALSE;

        paddingRemaining -= chunk;
    }


    Arazu_u8* sectionBuffer = object->context->allocator.allocate(&object->context->allocator, biggestSectionSize);
    if (!sectionBuffer)
        return ARAZU_ERROR_INTERNAL;

    for (Arazu_uValue i = 0; i < object->sectionCount; i++)
    {
        const Arazu_Object_Section* section = Arazu_Object_GetConstSection(object, i);
        memcpy(sectionBuffer, section->content, section->size);

        if (useAddend != ARAZU_TRUE)
        {
            const Arazu_Object_Relocation* relocation = section->firstRelocation;
            for (Arazu_uValue j = 0; j < section->relocationCount; j++)
            {
                const Arazu_uValue bitCount = relocation->size;
                const Arazu_uValue bitOffset = 0; // TODO

                if (section->size < (relocation->offsetInSection + ((bitOffset + bitCount + 7) / 8)))
                {
                    object->context->allocator.free(&object->context->allocator, sectionBuffer);
                    return ARAZU_ERROR_INTERNAL;
                }

                for (Arazu_Size k = 0; k < bitCount; k++)
                {
                    const Arazu_Size pos = bitOffset + k;
                    const Arazu_Size byteIndex = pos / 8;
                    const Arazu_u8 bitInByteIndex = pos % 8;

                    Arazu_u64 destBitPos;
                    if (isLittleEndian == ARAZU_TRUE)
                        destBitPos = bitInByteIndex;
                    else
                        destBitPos = 7 - bitInByteIndex; // TODO: Check

                    Arazu_u8 bitValue = (Arazu_u8)((relocation->addend >> (bitCount - 1 - k)) & 1);

                    if (bitValue)
                        sectionBuffer[relocation->offsetInSection + byteIndex] |= (Arazu_u8)(1u << destBitPos);
                    else
                        sectionBuffer[relocation->offsetInSection + byteIndex] &= (Arazu_u8)~(1u << destBitPos);
                }

                relocation = relocation->next;
            }
        }

        if (file->operations->write(file, sectionBuffer, section->size) != section->size)
        {
            object->context->allocator.free(&object->context->allocator, sectionBuffer);
            return ARAZU_ERROR_INTERNAL;
        }

        paddingRemaining = (elfAlignment - section->size % elfAlignment) % elfAlignment;
        while (paddingRemaining > 0)
        {
            const Arazu_Size chunk = (sizeof(paddingBuffer) < paddingRemaining) ? sizeof(paddingBuffer) : paddingRemaining;

            if (file->operations->write(file, paddingBuffer, chunk) != chunk)
                return ARAZU_FALSE;

            paddingRemaining -= chunk;
        }

        if (section->relocationCount <= 0) continue;

        const Arazu_Object_Relocation* relocation = section->firstRelocation;
        for (Arazu_uValue j = 0; j < section->relocationCount; j++)
        {
            Arazu_u8 relocationEntryBuffer[ELF_RELOCATION_ENTRY_SIZE];

            Arazu_u32 sym = 0; // TODO: Fix this
            Arazu_u32 type = 0; // TODO: Fix this

            if (is64 != ARAZU_TRUE)
            {
                if (relocation->offsetInSection > 0xFFFFFFFF)
                {
                    object->context->allocator.free(&object->context->allocator, sectionBuffer);
                    return ARAZU_ERROR_INTERNAL;
                }

                if (relocation->addend > 0xFFFFFFFF)
                {
                    object->context->allocator.free(&object->context->allocator, sectionBuffer);
                    return ARAZU_ERROR_INTERNAL;
                }

                if (sym > 0xFFFFFF)
                {
                    object->context->allocator.free(&object->context->allocator, sectionBuffer);
                    return ARAZU_ERROR_INTERNAL;
                }

                if (type > 0xFF)
                {
                    object->context->allocator.free(&object->context->allocator, sectionBuffer);
                    return ARAZU_ERROR_INTERNAL;
                }
            }

            Arazu_u64 info;
            if (is64)
                info = ((Arazu_u64)sym << 32) | (Arazu_u64)type;
            else
                info = (sym << 8) | (type & 0xFF);

            Arazu_Size relocationEntrySize;
            if (useAddend == ARAZU_TRUE)
            {
                if (is64 == ARAZU_TRUE)
                {
                    relocationEntrySize = ELF_RELOCATION_RELA_SIZE64;
                    Arazu_Write_Endian_u64(isLittleEndian, relocationEntryBuffer, relocation->offsetInSection);
                    Arazu_Write_Endian_u64(isLittleEndian, relocationEntryBuffer + 8, info);
                    Arazu_Write_Endian_u64(isLittleEndian, relocationEntryBuffer + 16, (Arazu_u64)relocation->addend);
                }
                else
                {
                    relocationEntrySize = ELF_RELOCATION_RELA_SIZE32;
                    Arazu_Write_Endian_u32(isLittleEndian, relocationEntryBuffer, (Arazu_u32)relocation->offsetInSection);
                    Arazu_Write_Endian_u32(isLittleEndian, relocationEntryBuffer + 4, (Arazu_u32)info);
                    Arazu_Write_Endian_u32(isLittleEndian, relocationEntryBuffer + 8, (Arazu_u32)(Arazu_u64)relocation->addend);
                }
            }
            else
            {
                if (is64 == ARAZU_TRUE)
                {
                    relocationEntrySize = ELF_RELOCATION_REL_SIZE64;
                    Arazu_Write_Endian_u64(isLittleEndian, relocationEntryBuffer, relocation->offsetInSection);
                    Arazu_Write_Endian_u64(isLittleEndian, relocationEntryBuffer + 8, info);
                }
                else
                {
                    relocationEntrySize = ELF_RELOCATION_REL_SIZE32;
                    Arazu_Write_Endian_u32(isLittleEndian, relocationEntryBuffer, (Arazu_u32)relocation->offsetInSection);
                    Arazu_Write_Endian_u32(isLittleEndian, relocationEntryBuffer + 4, (Arazu_u32)info);
                }
            }

            if (file->operations->write(file, relocationEntryBuffer, relocationEntrySize) != relocationEntrySize)
            {
                object->context->allocator.free(&object->context->allocator, sectionBuffer);
                return ARAZU_ERROR_INTERNAL;
            }

            relocation = relocation->next;
        }

        paddingRemaining = (elfAlignment - section->size % elfAlignment) % elfAlignment;
        while (paddingRemaining > 0)
        {
            const Arazu_Size chunk = (sizeof(paddingBuffer) < paddingRemaining) ? sizeof(paddingBuffer) : paddingRemaining;

            if (file->operations->write(file, paddingBuffer, chunk) != chunk)
                return ARAZU_FALSE;

            paddingRemaining -= chunk;
        }
    }

    object->context->allocator.free(&object->context->allocator, sectionBuffer);


    // SYMTAB
    Arazu_u8 symtabEntryBuffer[ELF_SYMTAB_ENTRY_SIZE] = {0};

    if (file->operations->write(file, symtabEntryBuffer, (is64 == ARAZU_TRUE) ? ELF_SYMTAB_ENTRY_SIZE_64 : ELF_SYMTAB_ENTRY_SIZE_32) != ((is64 == ARAZU_TRUE) ? ELF_SYMTAB_ENTRY_SIZE_64 : ELF_SYMTAB_ENTRY_SIZE_32))
        return ARAZU_ERROR_INTERNAL;

    // TODO: Maybe file name

    currentSectionIndex = 1;
    for (Arazu_Size i = 0; i < object->sectionCount; i++)
    {
        const Arazu_Object_Section* section = Arazu_Object_GetConstSection(object, i);

        if (currentSectionIndex > 0xFFFF)
            return ARAZU_ERROR_INTERNAL; // TODO: Check

        if (is64 == ARAZU_TRUE)
        {
            Arazu_Write_Endian_u32(isLittleEndian, symtabEntryBuffer, 0);
            Arazu_Write_Endian_u8(isLittleEndian, symtabEntryBuffer + 4, 0);
            Arazu_Write_Endian_u8(isLittleEndian, symtabEntryBuffer + 5, 0);
            Arazu_Write_Endian_u16(isLittleEndian, symtabEntryBuffer + 6, (Arazu_u16)currentSectionIndex);
            Arazu_Write_Endian_u64(isLittleEndian, symtabEntryBuffer + 8, 0);
            Arazu_Write_Endian_u64(isLittleEndian, symtabEntryBuffer + 16, 0);
        }
        else
        {
            Arazu_Write_Endian_u32(isLittleEndian, symtabEntryBuffer, 0);
            Arazu_Write_Endian_u32(isLittleEndian, symtabEntryBuffer + 4, 0);
            Arazu_Write_Endian_u32(isLittleEndian, symtabEntryBuffer + 8, 0);
            Arazu_Write_Endian_u8(isLittleEndian, symtabEntryBuffer + 12, 0);
            Arazu_Write_Endian_u8(isLittleEndian, symtabEntryBuffer + 13, 0);
            Arazu_Write_Endian_u16(isLittleEndian, symtabEntryBuffer + 14, (Arazu_u16)currentSectionIndex);
        }

        if (file->operations->write(file, symtabEntryBuffer, (is64 == ARAZU_TRUE) ? ELF_SYMTAB_ENTRY_SIZE_64 : ELF_SYMTAB_ENTRY_SIZE_32) != ((is64 == ARAZU_TRUE) ? ELF_SYMTAB_ENTRY_SIZE_64 : ELF_SYMTAB_ENTRY_SIZE_32))
            return ARAZU_ERROR_INTERNAL;

        currentSectionIndex++;
        if (section->relocationCount > 0)
            currentSectionIndex++;
    }

    for (int run = 0; run < 2; run++)
    {
        for (Arazu_Size i = 0; i < object->symbolCount; i++)
        {
            const Arazu_Object_Symbol* symbol = Arazu_Object_GetConstSymbol(object, i);

            if (run == 0 && symbol->visibility != ARAZU_OBJECT_SYMBOL_VISIBILITY_GLOBAL)
                continue;
            if (run == 1 && symbol->visibility != ARAZU_OBJECT_SYMBOL_VISIBILITY_LOCAL)
                continue;

            Arazu_u32 name = 0; /* TODO */
            Arazu_u8 info = 0; /* TODO */
            Arazu_u8 other = 0; /* TODO */
            Arazu_u16 sectionIndex = 0; /* TODO */

            Arazu_u64 value = symbol->value;
            Arazu_u64 size = 0;

            if (is64 == ARAZU_TRUE)
            {
                Arazu_Write_Endian_u32(isLittleEndian, symtabEntryBuffer, name);
                Arazu_Write_Endian_u8(isLittleEndian, symtabEntryBuffer + 4, info);
                Arazu_Write_Endian_u8(isLittleEndian, symtabEntryBuffer + 5, other);
                Arazu_Write_Endian_u16(isLittleEndian, symtabEntryBuffer + 6, sectionIndex);
                Arazu_Write_Endian_u64(isLittleEndian, symtabEntryBuffer + 8,value);
                Arazu_Write_Endian_u64(isLittleEndian, symtabEntryBuffer + 16, size);
            }
            else
            {
                if (value > 0xFFFFFFFF) // TODO: Could be signed
                    return ARAZU_ERROR_INTERNAL;

                if (size > 0xFFFFFFFF)
                    return ARAZU_ERROR_INTERNAL;

                Arazu_Write_Endian_u32(isLittleEndian, symtabEntryBuffer, name);
                Arazu_Write_Endian_u32(isLittleEndian, symtabEntryBuffer + 4, (Arazu_u32)value);
                Arazu_Write_Endian_u32(isLittleEndian, symtabEntryBuffer + 8, (Arazu_u32)size);
                Arazu_Write_Endian_u8(isLittleEndian, symtabEntryBuffer + 12, info);
                Arazu_Write_Endian_u8(isLittleEndian, symtabEntryBuffer + 13, other);
                Arazu_Write_Endian_u16(isLittleEndian, symtabEntryBuffer + 14, sectionIndex);
            }
        }
    }


    // TODO


    return ARAZU_ERROR_INTERNAL;
}
