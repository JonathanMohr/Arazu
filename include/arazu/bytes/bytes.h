#ifndef ARAZU_BYTES_BYTES_H
#define ARAZU_BYTES_BYTES_H


#include <arazu/types.h>
#include <arazu/bytes/raw.h>
#include <arazu/bytes/endian.h>


#ifdef __cplusplus
extern "C" {
#endif


#define ARAZU_INTERNAL_READ_FUNCTION(endianness, type) \
    static inline Arazu_##type Arazu_Read_##endianness##_##type(const void* pointer) \
    { \
        Arazu_##type raw = Arazu_Read_##type((const Arazu_u8*)pointer); \
        return Arazu_Endian_Convert_##type##_##endianness(raw); \
    }

#define ARAZU_INTERNAL_WRITE_FUNCTION(endianness, type) \
    static inline void Arazu_Write_##endianness##_##type(void* pointer, Arazu_##type val) \
    { \
        Arazu_##type raw = Arazu_Endian_Convert_##type##_##endianness(val); \
        Arazu_Write_##type((Arazu_u8*)pointer, raw); \
    }


ARAZU_INTERNAL_READ_FUNCTION(Le, u8)
ARAZU_INTERNAL_READ_FUNCTION(Le, u16)
ARAZU_INTERNAL_READ_FUNCTION(Le, u32)
ARAZU_INTERNAL_READ_FUNCTION(Le, u64)

ARAZU_INTERNAL_WRITE_FUNCTION(Le, u8)
ARAZU_INTERNAL_WRITE_FUNCTION(Le, u16)
ARAZU_INTERNAL_WRITE_FUNCTION(Le, u32)
ARAZU_INTERNAL_WRITE_FUNCTION(Le, u64)

ARAZU_INTERNAL_READ_FUNCTION(Be, u8)
ARAZU_INTERNAL_READ_FUNCTION(Be, u16)
ARAZU_INTERNAL_READ_FUNCTION(Be, u32)
ARAZU_INTERNAL_READ_FUNCTION(Be, u64)

ARAZU_INTERNAL_WRITE_FUNCTION(Be, u8)
ARAZU_INTERNAL_WRITE_FUNCTION(Be, u16)
ARAZU_INTERNAL_WRITE_FUNCTION(Be, u32)
ARAZU_INTERNAL_WRITE_FUNCTION(Be, u64)


/*
#define ARAZU_INTERNAL_BUFFER_READ_FUNCTION(endianness, type) \
    static inline Arazu_##type Arazu_Read_Buffer_##endianness##_##type(const Arazu_u8** pointer) \
    { \
        Arazu_##type raw = Arazu_Read_##type(*pointer); \
        *pointer += sizeof(Arazu_##type); \
        return Arazu_Endian_Convert_##type##_##endianness(raw); \
    }

#define ARAZU_INTERNAL_BUFFER_WRITE_FUNCTION(endianness, type) \
    static inline void Arazu_Write_Buffer_##endianness##_##type(Arazu_u8** pointer, Arazu_##type val) \
    { \
        Arazu_##type raw = Arazu_Endian_Convert_##type##_##endianness(val); \
        Arazu_Write_##type(*pointer, raw); \
        *pointer += sizeof(Arazu_##type); \
    }


ARAZU_INTERNAL_BUFFER_READ_FUNCTION(Le, u8)
ARAZU_INTERNAL_BUFFER_READ_FUNCTION(Le, u16)
ARAZU_INTERNAL_BUFFER_READ_FUNCTION(Le, u32)
ARAZU_INTERNAL_BUFFER_READ_FUNCTION(Le, u64)

ARAZU_INTERNAL_BUFFER_WRITE_FUNCTION(Le, u8)
ARAZU_INTERNAL_BUFFER_WRITE_FUNCTION(Le, u16)
ARAZU_INTERNAL_BUFFER_WRITE_FUNCTION(Le, u32)
ARAZU_INTERNAL_BUFFER_WRITE_FUNCTION(Le, u64)

ARAZU_INTERNAL_BUFFER_READ_FUNCTION(Be, u8)
ARAZU_INTERNAL_BUFFER_READ_FUNCTION(Be, u16)
ARAZU_INTERNAL_BUFFER_READ_FUNCTION(Be, u32)
ARAZU_INTERNAL_BUFFER_READ_FUNCTION(Be, u64)

ARAZU_INTERNAL_BUFFER_WRITE_FUNCTION(Be, u8)
ARAZU_INTERNAL_BUFFER_WRITE_FUNCTION(Be, u16)
ARAZU_INTERNAL_BUFFER_WRITE_FUNCTION(Be, u32)
ARAZU_INTERNAL_BUFFER_WRITE_FUNCTION(Be, u64)
*/


#ifdef __cplusplus
}
#endif

#endif
