#ifndef ARAZU_CORE_OBJECT_OBJECT_H
#define ARAZU_CORE_OBJECT_OBJECT_H

#ifdef __cplusplus
extern "C" {
#endif


#include <arazu/result.h>
#include <arazu/context.h>

#include <arazu/file/file.h>

#include <arazu/object/section.h>
#include <arazu/object/relocation.h>
#include <arazu/object/symbol.h>


typedef Arazu_u64 Arazu_Architecture;
#define ARAZU_ARCHITECTURE_X86    ((Arazu_Architecture)1)
#define ARAZU_ARCHITECTURE_X86_64 ((Arazu_Architecture)2)


typedef struct Arazu_Object Arazu_Object;


typedef struct Arazu_Object_Operations
{
    void (*destroy)(Arazu_Object* object);


    /** Initialize specific section data in sections array */
    Arazu_Result (*initializeSection)(Arazu_Object* object, Arazu_Size index);

    /** Cleanup section in sections array */
    Arazu_Result (*cleanupSection)(Arazu_Object* object, Arazu_Size index);


    /** Initialize specific symbol data in symbols array */
    Arazu_Result (*initializeSymbol)(Arazu_Object* object, Arazu_Size index);

    /** Cleanup symbol in symbols array */
    Arazu_Result (*cleanupSymbol)(Arazu_Object* object, Arazu_Size index);


    /** Initialize specific relocation data in relocations array*/
    Arazu_Result (*initializeRelocation)(Arazu_Object* object, Arazu_Size index);

    /** Cleanup relocation in relocations array */
    Arazu_Result (*cleanupRelocation)(Arazu_Object* object, Arazu_Size index);


    Arazu_Result (*writeToFile)(const Arazu_Object* object, Arazu_File_Device* file);

} Arazu_Object_Operations;


struct Arazu_Object
{
    const Arazu_Object_Operations* operations;
    Arazu_Context* context;

    void* data;

    Arazu_Size sectionCount;
    Arazu_Size sectionSize; // Size of section in array
    void* sections; // Array of struct with Arazu_Object_Section as first element

    Arazu_Size symbolCount;
    Arazu_Size symbolSize; // Size of symbol in array
    void* symbols; // Array of struct with Arazu_Object_Symbol as first element

    Arazu_Size relocationCount;
    Arazu_Size relocationSize; // Size of relocation in array
    void* relocations; // Array of struct with Arazu_Object_Relocation as first element

    Arazu_Architecture architecture;
};


typedef struct Arazu_Object_Interface
{
    Arazu_Result (*createObject)(Arazu_Object* objectOut, Arazu_Context* context, Arazu_Architecture architecture);
} Arazu_Object_Interface;


static inline Arazu_Object_Section* Arazu_Object_GetSection(Arazu_Object* object, Arazu_Size index)
{
    Arazu_u8* sections = object->sections;
    return (Arazu_Object_Section*)(void*)sections + object->sectionSize * index;
}

static inline Arazu_Object_Symbol* Arazu_Object_GetSymbol(Arazu_Object* object, Arazu_Size index)
{
    Arazu_u8* symbols = object->symbols;
    return (Arazu_Object_Symbol*)(void*)symbols + object->symbolSize * index;
}

static inline Arazu_Object_Relocation* Arazu_Object_GetRelocation(Arazu_Object* object, Arazu_Size index)
{
    Arazu_u8* relocations = object->relocations;
    return (Arazu_Object_Relocation*)(void*)relocations + object->relocationSize * index;
}


static inline const Arazu_Object_Section* Arazu_Object_GetConstSection(const Arazu_Object* object, Arazu_Size index)
{
    const Arazu_u8* sections = (const Arazu_u8*)object->sections;
    return (const Arazu_Object_Section*)(const void*)sections + object->sectionSize * index;
}

static inline const Arazu_Object_Symbol* Arazu_Object_GetConstSymbol(const Arazu_Object* object, Arazu_Size index)
{
    const Arazu_u8* symbols = (const Arazu_u8*)object->symbols;
    return (const Arazu_Object_Symbol*)(const void*)symbols + object->symbolSize * index;
}

static inline const Arazu_Object_Relocation* Arazu_Object_GetConstRelocation(const Arazu_Object* object, Arazu_Size index)
{
    const Arazu_u8* relocations = (const Arazu_u8*)object->relocations;
    return (const Arazu_Object_Relocation*)(const void*)relocations + object->relocationSize * index;
}


#ifdef __cplusplus
}
#endif

#endif
