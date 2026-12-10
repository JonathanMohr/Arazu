#ifndef ARAZU_BYTES_ENDIAN_H
#define ARAZU_BYTES_ENDIAN_H


#include <arazu/detail.h>
#include <arazu/types.h>


#ifdef __cplusplus
extern "C" {
#endif


#define ARAZU_INTERNAL_BYTES_ENDIAN_STUFF(type) \
    static inline Arazu_##type Arazu_Internal_Keep_##type(Arazu_##type val) \
    { return val; } \
    static inline Arazu_##type Arazu_Internal_Swap_##type(Arazu_##type val)


ARAZU_INTERNAL_BYTES_ENDIAN_STUFF(u8)
{
    return val;
}

ARAZU_INTERNAL_BYTES_ENDIAN_STUFF(u16)
{
    return (Arazu_u16)(val << 8) | (Arazu_u16)(val >> 8);
}

ARAZU_INTERNAL_BYTES_ENDIAN_STUFF(u32)
{
    return ((val << 24) & 0xFF000000) |
           ((val << 8)  & 0x00FF0000) |
           ((val >> 8)  & 0x0000FF00) |
           ((val >> 24) & 0x000000FF);
}

ARAZU_INTERNAL_BYTES_ENDIAN_STUFF(u64)
{
    return ((val << 56) & 0xFF00000000000000) |
           ((val << 40) & 0x00FF000000000000) |
           ((val << 24) & 0x0000FF0000000000) |
           ((val << 8)  & 0x000000FF00000000) |
           ((val >> 8)  & 0x00000000FF000000) |
           ((val >> 24) & 0x0000000000FF0000) |
           ((val >> 40) & 0x000000000000FF00) |
           ((val >> 56) & 0x00000000000000FF);
}


#if defined(ARAZU_DETAIL_LITTLE_ENDIAN)

#   define ARAZU_INTERNAL_LE_FUNCTION Keep
#   define ARAZU_INTERNAL_BE_FUNCTION Swap

#elif defined(ARAZU_DETAIL_BIG_ENDIAN)

#   define ARAZU_INTERNAL_LE_FUNCTION Swap
#   define ARAZU_INTERNAL_BE_FUNCTION Keep

#endif


#define ARAZU_INTERNAL_GET_ENDIAN_FUNCTION(f, type) \
    ARAZU_INTERNAL_CONCAT(Arazu_Internal_, ARAZU_INTERNAL_CONCAT(f, _##type))


#define Arazu_Endian_Convert_u8_Le(val) ARAZU_INTERNAL_GET_ENDIAN_FUNCTION(ARAZU_INTERNAL_LE_FUNCTION, u8)(val)
#define Arazu_Endian_Convert_u16_Le(val) ARAZU_INTERNAL_GET_ENDIAN_FUNCTION(ARAZU_INTERNAL_LE_FUNCTION, u16)(val)
#define Arazu_Endian_Convert_u32_Le(val) ARAZU_INTERNAL_GET_ENDIAN_FUNCTION(ARAZU_INTERNAL_LE_FUNCTION, u32)(val)
#define Arazu_Endian_Convert_u64_Le(val) ARAZU_INTERNAL_GET_ENDIAN_FUNCTION(ARAZU_INTERNAL_LE_FUNCTION, u64)(val)

#define Arazu_Endian_Convert_u8_Be(val) ARAZU_INTERNAL_GET_ENDIAN_FUNCTION(ARAZU_INTERNAL_BE_FUNCTION, u8)(val)
#define Arazu_Endian_Convert_u16_Be(val) ARAZU_INTERNAL_GET_ENDIAN_FUNCTION(ARAZU_INTERNAL_BE_FUNCTION, u16)(val)
#define Arazu_Endian_Convert_u32_Be(val) ARAZU_INTERNAL_GET_ENDIAN_FUNCTION(ARAZU_INTERNAL_BE_FUNCTION, u32)(val)
#define Arazu_Endian_Convert_u64_Be(val) ARAZU_INTERNAL_GET_ENDIAN_FUNCTION(ARAZU_INTERNAL_BE_FUNCTION, u64)(val)


#ifdef __cplusplus
}
#endif

#endif
