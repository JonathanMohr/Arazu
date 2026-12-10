#include <arazu/types.h>


/* NOLINTNEXTLINE(misc-use-internal-linkage) */
ARAZU_DETAIL_WEAK_FUNCTION(void*, memcpy, (void* s1, const void* s2, Arazu_Support_size_t n),
{
    unsigned char* d = (unsigned char*)s1;
    const unsigned char* s = (const unsigned char*)s2;
    Arazu_Support_size_t i;

    for (i = 0; i < n; i++)
        d[i] = s[i];

    return s1;
})

/* NOLINTNEXTLINE(misc-use-internal-linkage) */
ARAZU_DETAIL_WEAK_FUNCTION(void*, memmove, (void* s1, const void* s2, Arazu_Support_size_t n),
{
    unsigned char* dst = (unsigned char*)s1;
    const unsigned char* src = (const unsigned char*)s2;
    Arazu_Support_size_t i;

    if (dst < src)
    {
        for (i = 0; i < n; i++)
            dst[i] = src[i];
    }
    else if (dst > src)
    {
        for (i = n; i > 0; i--)
            dst[i - 1] = src[i - 1];
    }

    return s1;
})


/* NOLINTNEXTLINE(misc-use-internal-linkage) */
ARAZU_DETAIL_WEAK_FUNCTION(void*, memswap, (void* s1, void* s2, Arazu_Support_size_t n),
{
    unsigned char* a = (unsigned char*)s1;
    unsigned char* b = (unsigned char*)s2;

    while (n--)
    {
        unsigned char tmp = *a;
        *a++ = *b;
        *b++ = tmp;
    }

    return s1;
})


/* NOLINTNEXTLINE(misc-use-internal-linkage) */
ARAZU_DETAIL_WEAK_FUNCTION(int, memcmp, (const void* s1, const void* s2, Arazu_Support_size_t n),
{
    const unsigned char* p1 = (const unsigned char*)s1;
    const unsigned char* p2 = (const unsigned char*)s2;
    Arazu_Support_size_t i;

    for (i = 0; i < n; i++)
    {
        if (p1[i] != p2[i])
            return (int)p1[i] - (int)p2[i];
    }

    return 0;
})


/* NOLINTNEXTLINE(misc-use-internal-linkage) */
ARAZU_DETAIL_WEAK_FUNCTION(void*, memset, (void* ptr, int val, Arazu_Support_size_t n),
{
    Arazu_u8* d = ptr;
    const Arazu_u8 c = (Arazu_u8)val;
    for (Arazu_Support_size_t i = 0; i < n; i++)
        d[i] = c;
    return ptr;
})
