#ifndef ARAZU_LELF_ELF_H
#define ARAZU_LELF_ELF_H

#ifdef __cplusplus
extern "C" {
#endif


#include "internal.h"
#include <arazu/object/object.h>


typedef struct
{
    Arazu_Object_Section section;
} Arazu_ELF_Section;


typedef struct
{
    Arazu_Object_Symbol symbol;
} Arazu_ELF_Symbol;


typedef struct
{
    Arazu_Object_Relocation relocation;
} Arazu_ELF_Relocation;


void Arazu_ELF_Destroy(Arazu_Object* object);

Arazu_Result Arazu_ELF_InitializeSection(Arazu_Object* object, Arazu_Size index);
Arazu_Result Arazu_ELF_CleanupSection(Arazu_Object* object, Arazu_Size index);

Arazu_Result Arazu_ELF_InitializeSymbol(Arazu_Object* object, Arazu_Size index);
Arazu_Result Arazu_ELF_CleanupSymbol(Arazu_Object* object, Arazu_Size index);

Arazu_Result Arazu_ELF_InitializeRelocation(Arazu_Object* object, Arazu_Size index);
Arazu_Result Arazu_ELF_CleanupRelocation(Arazu_Object* object, Arazu_Size index);

Arazu_Result Arazu_ELF_WriteToFile(const Arazu_Object* object, Arazu_File_Device* file);


#ifdef __cplusplus
}
#endif

#endif
