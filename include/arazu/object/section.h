#ifndef ARAZU_CORE_OBJECT_SECTION_H
#define ARAZU_CORE_OBJECT_SECTION_H

#include "arazu/types.h"
#ifdef __cplusplus
extern "C" {
#endif


#include <arazu/context.h>

#include <arazu/object/relocation.h>
#include <arazu/object/symbol.h>


typedef Arazu_u64 Arazu_Object_Section_Flags;
#define ARAZU_OBJECT_SECTION_FLAGS_ALLOCATED  ((Arazu_Object_Section_Flags)1 << 0)
#define ARAZU_OBJECT_SECTION_FLAGS_EXECUTABLE ((Arazu_Object_Section_Flags)1 << 1)
#define ARAZU_OBJECT_SECTION_FLAGS_WRITABLE   ((Arazu_Object_Section_Flags)1 << 2)

typedef Arazu_u16 Arazu_Object_Section_Type;
#define ARAZU_OBJECT_SECTION_TYPE_INITIALIZED   ((Arazu_Object_Section_Type)0)
#define ARAZU_OBJECT_SECTION_TYPE_UNINITIALIZED ((Arazu_Object_Section_Type)1)

typedef struct Arazu_Object_Section
{
    Arazu_Object_Section_Flags flags;

    Arazu_uValue alignment;

    Arazu_String name;
    
    Arazu_Size size;
    Arazu_Size relocationCount;
    Arazu_Size symbolCount;

    Arazu_Size contentCapacity;

    Arazu_Object_Symbol* firstSymbol;
    Arazu_Object_Relocation* firstRelocation;

    Arazu_u8* content;

    Arazu_Object_Section_Type type;
} Arazu_Object_Section;


#ifdef __cplusplus
}
#endif

#endif
