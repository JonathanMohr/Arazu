#ifndef ARAZU_FILE_FILE_H
#define ARAZU_FILE_FILE_H

#ifdef __cplusplus
extern "C" {
#endif


#include <arazu/types.h>


typedef struct Arazu_File_Device Arazu_File_Device;


typedef struct Arazu_File_Operations
{
    Arazu_Bool (*close)(Arazu_File_Device* file);

    Arazu_Size (*read)(Arazu_File_Device* file, void* data, Arazu_Size size);
    Arazu_Size (*write)(Arazu_File_Device* file, const void* data, Arazu_Size size);
    Arazu_Bool (*seek)(Arazu_File_Device* file, Arazu_FileSize pos);
} Arazu_File_Operations;


struct Arazu_File_Device
{
    const Arazu_File_Operations* operations;

    void* data;

    Arazu_FileSize currentPos;
    Arazu_FileSize fileSize;

    Arazu_Bool readonly;
};


#ifdef __cplusplus
}
#endif

#endif
