#include "elf.h"

#include <arazu/bytes/bytes.h>

Arazu_Result Arazu_ELF_WriteToFile(const Arazu_Object* object, Arazu_File_Device* file)
{
    Arazu_Bool is64 = ARAZU_FALSE;
    if (object->architecture == ARAZU_ARCHITECTURE_X86_64)
        is64 = ARAZU_TRUE;

    const Arazu_Bool isLittleEndian = ARAZU_TRUE;
    const Arazu_Bool useAddend = is64;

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
    headerBufferPtr += 2;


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
    Arazu_Write_Endian_u16(isLittleEndian, headerBufferPtr, 0); // TODO: Set it
    headerBufferPtr += 2;

    // section name string table index
    Arazu_Write_Endian_u16(isLittleEndian, headerBufferPtr, 0); // TODO: Set it
    headerBufferPtr += 2;

    if (file->operations->write(file, headerBuffer, ELF_HEADER_SIZE) != ELF_HEADER_SIZE)
        return ARAZU_ERROR_INTERNAL;

    // TODO
    (void)useAddend;

    return ARAZU_ERROR_INTERNAL;
}
