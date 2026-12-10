#include <arazu/elf/elf.h>

#include "elf.h"


static Arazu_Object_Operations Arazu_ELF_Operations = {
    Arazu_ELF_Destroy,
    Arazu_ELF_InitializeSection,
    Arazu_ELF_CleanupSection,
    Arazu_ELF_InitializeSymbol,
    Arazu_ELF_CleanupSymbol,
    Arazu_ELF_InitializeRelocation,
    Arazu_ELF_CleanupRelocation,
    Arazu_ELF_WriteToFile
};


static Arazu_Result Arazu_ELF_Create_Object(Arazu_Object* objectOut, Arazu_Context* context, Arazu_Architecture architecture)
{
    (void)context;

    objectOut->operations = &Arazu_ELF_Operations;
    objectOut->context = context;

    objectOut->data = ARAZU_NULL;

    objectOut->sectionCount = 0;
    objectOut->sectionSize = sizeof(Arazu_ELF_Section);
    objectOut->sections = ARAZU_NULL;

    objectOut->symbolCount = 0;
    objectOut->symbolSize = sizeof(Arazu_ELF_Symbol);
    objectOut->symbols = ARAZU_NULL;

    objectOut->relocationCount = 0;
    objectOut->relocationSize = sizeof(Arazu_ELF_Relocation);
    objectOut->relocations = ARAZU_NULL;

    objectOut->architecture = architecture;

    return ARAZU_SUCCESS;
}

void Arazu_ELF_Destroy(Arazu_Object* object)
{
    (void)object;
}


Arazu_Object_Interface Arazu_Object_ELF_Interface = {
    Arazu_ELF_Create_Object
};
