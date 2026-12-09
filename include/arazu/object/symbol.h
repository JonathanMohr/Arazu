#ifndef ARAZU_CORE_OBJECT_SYMBOL_H
#define ARAZU_CORE_OBJECT_SYMBOL_H

#ifdef __cplusplus
extern "C" {
#endif


#include <arazu/context.h>


typedef Arazu_u16 Arazu_Object_Symbol_State;
#define ARAZU_OBJECT_SYMBOL_STATE_IN_SECTION ((Arazu_Object_Symbol_State)0)
#define ARAZU_OBJECT_SYMBOL_STATE_ABSOLUTE   ((Arazu_Object_Symbol_State)1)
#define ARAZU_OBJECT_SYMBOL_STATE_UNDEFINED  ((Arazu_Object_Symbol_State)2)

typedef Arazu_u16 Arazu_Object_Symbol_Visibility;
#define ARAZU_OBJECT_SYMBOL_VISIBILITY_LOCAL  ((Arazu_Object_Symbol_Visibility)0)
#define ARAZU_OBJECT_SYMBOL_VISIBILITY_GLOBAL ((Arazu_Object_Symbol_Visibility)1)

typedef struct Arazu_Object_Symbol
{
    // Linked-list for symbols in specific context (e.g. section)
    struct Arazu_Object_Symbol* next;

    Arazu_uValue value;
    Arazu_String name;

    Arazu_Size sectionIndex;

    Arazu_Object_Symbol_State state;
    Arazu_Object_Symbol_Visibility visibility;
} Arazu_Object_Symbol;


#ifdef __cplusplus
}
#endif

#endif
