#ifndef ARAZU_BYTES_RAW_H
#define ARAZU_BYTES_RAW_H


#include <arazu/base.h>
#include <arazu/types.h>


#ifdef __cplusplus
extern "C" {
#endif


#define ARAZU_INTERNAL_BYTES_RAW_READ_FUNCTION(type) \
    static inline Arazu_##type Arazu_Read_##type(const Arazu_u8* pointer) \
    { \
        Arazu_##type val; \
        memcpy(&val, pointer, sizeof(Arazu_##type)); \
        return val; \
    }

#define ARAZU_INTERNAL_BYTES_RAW_WRITE_FUNCTION(type) \
    static inline void Arazu_Write_##type(Arazu_u8* pointer, Arazu_##type val) \
    { \
        memcpy(pointer, &val, sizeof(Arazu_##type)); \
    }


ARAZU_INTERNAL_BYTES_RAW_READ_FUNCTION(u8)
ARAZU_INTERNAL_BYTES_RAW_READ_FUNCTION(u16)
ARAZU_INTERNAL_BYTES_RAW_READ_FUNCTION(u32)
ARAZU_INTERNAL_BYTES_RAW_READ_FUNCTION(u64)

ARAZU_INTERNAL_BYTES_RAW_WRITE_FUNCTION(u8)
ARAZU_INTERNAL_BYTES_RAW_WRITE_FUNCTION(u16)
ARAZU_INTERNAL_BYTES_RAW_WRITE_FUNCTION(u32)
ARAZU_INTERNAL_BYTES_RAW_WRITE_FUNCTION(u64)


#ifdef __cplusplus
}
#endif

#endif
