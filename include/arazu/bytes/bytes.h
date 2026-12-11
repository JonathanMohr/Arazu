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

ARAZU_INTERNAL_READ_FUNCTION(Be, u8)
ARAZU_INTERNAL_READ_FUNCTION(Be, u16)
ARAZU_INTERNAL_READ_FUNCTION(Be, u32)
ARAZU_INTERNAL_READ_FUNCTION(Be, u64)

#define Arazu_Read_Endian_u8(littleEndian, val) \
    ((littleEndian) ? Arazu_Read_Le_u8(val) : Arazu_Read_Be_u8(val))
#define Arazu_Read_Endian_u16(littleEndian, val) \
    ((littleEndian) ? Arazu_Read_Le_u16(val) : Arazu_Read_Be_u16(val))
#define Arazu_Read_Endian_u32(littleEndian, val) \
    ((littleEndian) ? Arazu_Read_Le_u32(val) : Arazu_Read_Be_u32(val))
#define Arazu_Read_Endian_u64(littleEndian, val) \
    ((littleEndian) ? Arazu_Read_Le_u64(val) : Arazu_Read_Be_u64(val))


ARAZU_INTERNAL_WRITE_FUNCTION(Le, u8)
ARAZU_INTERNAL_WRITE_FUNCTION(Le, u16)
ARAZU_INTERNAL_WRITE_FUNCTION(Le, u32)
ARAZU_INTERNAL_WRITE_FUNCTION(Le, u64)

ARAZU_INTERNAL_WRITE_FUNCTION(Be, u8)
ARAZU_INTERNAL_WRITE_FUNCTION(Be, u16)
ARAZU_INTERNAL_WRITE_FUNCTION(Be, u32)
ARAZU_INTERNAL_WRITE_FUNCTION(Be, u64)

#define Arazu_Write_Endian_u8(littleEndian, pointer, val) \
    ((littleEndian) ? Arazu_Write_Le_u8(pointer, val) : Arazu_Write_Be_u8(pointer, val))
#define Arazu_Write_Endian_u16(littleEndian, pointer, val) \
    ((littleEndian) ? Arazu_Write_Le_u16(pointer, val) : Arazu_Write_Be_u16(pointer, val))
#define Arazu_Write_Endian_u32(littleEndian, pointer, val) \
    ((littleEndian) ? Arazu_Write_Le_u32(pointer, val) : Arazu_Write_Be_u32(pointer, val))
#define Arazu_Write_Endian_u64(littleEndian, pointer, val) \
    ((littleEndian) ? Arazu_Write_Le_u64(pointer, val) : Arazu_Write_Be_u64(pointer, val))


#ifdef __cplusplus
}
#endif

#endif
