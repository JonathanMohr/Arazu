#ifndef ARAZU_NATIVE_IO_H
#define ARAZU_NATIVE_IO_H

#ifdef __cplusplus
extern "C" {
#endif


#include <arazu/file/file.h>
#include <arazu/result.h>


ARAZU_DETAIL_API Arazu_Result Arazu_Native_File_Open(const char* path, const char* mode, Arazu_File_Device* fileOut);


#ifdef __cplusplus
}
#endif

#endif
