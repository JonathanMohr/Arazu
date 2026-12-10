#ifndef ARAZU_BASE_H
#define ARAZU_BASE_H


#include <arazu/detail.h>
#include <arazu/types.h>


#ifdef __cplusplus
extern "C" {
#endif


#ifdef ARAZU_BASE_HEADER
#   include ARAZU_BASE_HEADER
#   ifndef ARAZU_BASE_HEADER_MEMSWAP
        void* memswap(void* s1, void* s2, Arazu_Support_size_t n);
#   endif
#else

    void* memcpy(void* restrict s1, const void* restrict s2, Arazu_Support_size_t n);
    void* memmove(void* s1, const void* s2, Arazu_Support_size_t n);

    void* memswap(void* restrict s1, void* restrict s2, Arazu_Support_size_t n);

    void* memset(void* s, int c, Arazu_Support_size_t n);

    int memcmp(const void* s1, const void* s2, Arazu_Support_size_t n);

#   if defined(ARAZU_DETAIL_CLANG) || defined(ARAZU_DETAIL_GCC)

#       define memcpy(s1, s2, n) __builtin_memcpy(s1, s2, n)
#       define memmove(s1, s2, n) __builtin_memmove(s1, s2, n)
#       define memswap(s1, s2, n) memswap(s1, s2, n)
#       define memset(s1, s2, n) __builtin_memset(s1, s2, n)
#       define memcmp(s1, s2, n) __builtin_memcmp(s1, s2, n)

#   endif

#endif


#ifdef __cplusplus
}
#endif

#endif
