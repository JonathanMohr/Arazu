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

    Arazu_Write_Le_u32(headerBufferPtr, ELF_HEADER_IDENT_MAGIC);

    Arazu_Write_Endian_u8(isLittleEndian, headerBufferPtr + 4, (is64 == ARAZU_TRUE) ? ELF_HEADER_IDENT_CLASS_64 : ELF_HEADER_IDENT_CLASS_32);
    Arazu_Write_Endian_u8(isLittleEndian, headerBufferPtr + 5, (isLittleEndian == ARAZU_TRUE) ? ELF_HEADER_IDENT_ENDIANNESS_LITTLE : ELF_HEADER_IDENT_ENDIANNESS_BIG);

    Arazu_Write_Endian_u8(isLittleEndian, headerBufferPtr + 6, ELF_HEADER_IDENT_VERSION);

    // TODO
    Arazu_Write_Endian_u8(isLittleEndian, headerBufferPtr + 7, ELF_HEADER_IDENT_OSABI_NONE);
    Arazu_Write_Endian_u8(isLittleEndian, headerBufferPtr + 8, ELF_HEADER_IDENT_ABIVERSION_UNSPECIFIED);

    headerBufferPtr += 16;

    // TODO

    if (file->operations->write(file, headerBuffer, (Arazu_Size)headerBufferPtr - (Arazu_Size)headerBuffer) != (Arazu_Size)headerBufferPtr - (Arazu_Size)headerBuffer)
        return ARAZU_ERROR_INTERNAL;

    // TODO
    (void)file;
    (void)is64;
    (void)isLittleEndian;
    (void)useAddend;
    (void)headerBufferPtr;

    return ARAZU_ERROR_INTERNAL;
}
