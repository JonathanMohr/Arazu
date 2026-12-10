#ifndef ARAZU_CORE_OBJECT_RELOCATION_H
#define ARAZU_CORE_OBJECT_RELOCATION_H

#include "arazu/types.h"
#ifdef __cplusplus
extern "C" {
#endif


#include <arazu/context.h>


typedef Arazu_u16 Arazu_Object_Relocation_Type;
#define ARAZU_OBJECT_RELOCATION_TYPE_ABSOLUTE    ((Arazu_Object_Relocation_Type)0)
#define ARAZU_OBJECT_RELOCATION_TYPE_PC_RELATIVE ((Arazu_Object_Relocation_Type)1)

typedef struct Arazu_Object_Relocation
{
    // Linked-list for relocation in specific context (e.g. section)
    struct Arazu_Object_Relocation* next;

    Arazu_Value addend;
    Arazu_Size offsetInSection;
    Arazu_Size relocationSectionIndex; // sectionIndex where to relocate

    Arazu_Size symbolIndex; // or sectionIndex if isSection

    Arazu_u16 size;
    Arazu_Object_Relocation_Type type;
    Arazu_Bool isSigned;

    Arazu_Bool littleEndian;
    Arazu_Bool isSection;
} Arazu_Object_Relocation;


#ifdef __cplusplus
}
#endif

#endif
