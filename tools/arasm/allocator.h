#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <arazu/context.h>

#include <stdlib.h>

static void* alloc_allocate(const Arazu_Allocator* a, Arazu_Size size)
{
    (void)a;
    return malloc(size);
}

static void alloc_free(const Arazu_Allocator* a, void* ptr)
{
    (void)a;
    if (ptr == ARAZU_NULL) return;
    free(ptr);
}

static void* alloc_reallocate(const Arazu_Allocator* a, void* ptr, Arazu_Size newSize)
{
    (void)a;

    if (newSize == 0)
    {
        free(ptr);
        return ARAZU_NULL;
    }

    if (ptr == ARAZU_NULL)
        return malloc((size_t)newSize);

    return realloc(ptr, (size_t)newSize);
}

static inline Arazu_Allocator make_allocator(void)
{
    Arazu_Allocator a = {
        alloc_allocate,
        alloc_free,
        alloc_reallocate,
        ARAZU_NULL
    };
    return a;
}

#endif
