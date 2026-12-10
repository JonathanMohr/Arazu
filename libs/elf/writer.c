#include "elf.h"

#include <arazu/bytes/bytes.h>

Arazu_Result Arazu_ELF_WriteToFile(const Arazu_Object* object, Arazu_File_Device* file)
{
    Arazu_Bool is64 = ARAZU_FALSE;
    if (object->architecture == ARAZU_ARCHITECTURE_X86_64)
        is64 = ARAZU_TRUE;

    const Arazu_Bool isLittleEndian = ARAZU_TRUE;
    const Arazu_Bool useAddend = is64;

    Arazu_u8 headerBuffer[ELF_HEADER_SIZE];
    Arazu_u8* headerBufferPtr = headerBuffer;

    Arazu_Write_Le_u32(headerBufferPtr, ELF_HEADER_IDENT_MAGIC);
    headerBufferPtr += 4;

    // TODO
    (void)file;
    (void)is64;
    (void)isLittleEndian;
    (void)useAddend;
    (void)headerBufferPtr;

    return ARAZU_ERROR_INTERNAL;
}
