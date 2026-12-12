#include "arazu/context.h"
#include "arazu/file/file.h"
#include "arazu/object/object.h"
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
        // TODO
    }


    // TODO
    (void)sectionNameLengths;
    (void)symbolNameLengths;
    (void)symbolCount;
    (void)localSymbolCount;
    (void)strtabIndex;
    (void)symtabIndex;
    (void)sectionHeaderPadding;
    (void)currentSectionNameOffset;
    (void)currentSectionIndex;
    (void)biggestSectionSize;

    return ARAZU_ERROR_INTERNAL;
}
