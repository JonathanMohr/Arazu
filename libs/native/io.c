#if defined(_WIN32)
#   ifndef _CRT_SECURE_NO_WARNINGS
        // NOLINTNEXTLINE
#       define _CRT_SECURE_NO_WARNINGS
#   endif
#   ifndef WIN32_LEAN_AND_MEAN
        // NOLINTNEXTLINE
#       define WIN32_LEAN_AND_MEAN
#   endif
#elif defined(__APPLE__) || defined(__linux__)
#   ifndef _XOPEN_SOURCE
        // NOLINTNEXTLINE
#       define _XOPEN_SOURCE 700
#   endif
#   ifndef _FILE_OFFSET_BITS
        // NOLINTNEXTLINE
#       define _FILE_OFFSET_BITS 64
#   endif
#else
#   error "Unknown OS"
#endif

#include <arazu/native/io.h>


#ifdef _WIN32
#   include <windows.h>
#   include <stdlib.h>
#   include <string.h>
#endif

#include <stdint.h>
#include <stdio.h>


static inline Arazu_Bool File_SeekRaw(FILE* file, Arazu_FileSize pos, int whence)
{
    if (pos > INT64_MAX)
        return ARAZU_FALSE;

#ifdef _WIN32
    if (_fseeki64(file, (int64_t)pos, whence) != 0)
        return ARAZU_FALSE;
#else
    if (fseeko(file, (int64_t)pos, whence) != 0)
        return ARAZU_FALSE;
#endif

    return ARAZU_TRUE;
}


static Arazu_Bool File_Close(Arazu_File_Device* file)
{
    FILE* f = file->data;
    return (fclose(f) == 0) ? ARAZU_TRUE : ARAZU_FALSE;
}


static Arazu_Size File_Read(Arazu_File_Device* file, void* data, Arazu_Size size)
{
    FILE* f = file->data;

    const size_t read = fread(data, 1, size, f);

    file->currentPos += read;

    return read;
}

static Arazu_Size File_Write(Arazu_File_Device* file, const void* data, Arazu_Size size)
{
    FILE* f = file->data;

    const size_t written = fwrite(data, 1, size, f);

    file->currentPos += written;
    if (file->currentPos > file->fileSize)
        file->fileSize = file->currentPos;

    return written;
}

static Arazu_Bool File_Seek(Arazu_File_Device* file, Arazu_FileSize pos)
{
    FILE* f = file->data;

    Arazu_Bool result = File_SeekRaw(f, pos, SEEK_SET);

    if (result == ARAZU_TRUE)
        file->currentPos = pos;

    return result;
}


static const Arazu_File_Operations operations = {
    File_Close,
    File_Read,
    File_Write,
    File_Seek
};


Arazu_Result Arazu_Native_File_Open(const char* path, const char* mode, Arazu_File_Device* fileOut)
{
    FILE* file;

#ifdef _WIN32
    if (strlen(mode) > 3)
        return ARAZU_ERROR_INTERNAL;

    const int wlen = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1, NULL, 0);
    if (wlen <= 0)
        return ARAZU_ERROR_INTERNAL;

    wchar_t* wpath = (wchar_t*)malloc((size_t)wlen * sizeof(wchar_t));
    if (!wpath)
        return ARAZU_ERROR_INTERNAL;

    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1, wpath, wlen) <= 0)
    {
        free(wpath);
        return ARAZU_ERROR_INTERNAL;
    }

    wchar_t wMode[4];
    {
        size_t i = 0;
        for (; mode[i] && i < 3; i++)
            wMode[i] = (wchar_t)mode[i];
        wMode[i] = L'\0';
    }

    file = _wfopen(wpath, wMode);
    free(wpath);
#else
    file = fopen(path, mode);
#endif

    if (!file)
        return ARAZU_ERROR_INTERNAL;

#ifdef _WIN32
    if (_fseeki64(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return ARAZU_ERROR_INTERNAL;
    }
    const int64_t size = _ftelli64(file);
#else
    if (fseeko(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return ARAZU_ERROR_INTERNAL;
    }
    const int64_t size = (int64_t)ftello(file);
#endif
    if (size < 0)
    {
        fclose(file);
        return ARAZU_ERROR_INTERNAL;
    }

    if (File_SeekRaw(file, 0, SEEK_SET) != ARAZU_TRUE)
    {
        fclose(file);
        return ARAZU_ERROR_INTERNAL;
    }

    fileOut->operations = &operations;
    fileOut->data = (void*)file;
    fileOut->currentPos = 0;
    fileOut->fileSize = (Arazu_FileSize)size;
    fileOut->readonly = ARAZU_FALSE; // TODO

    return ARAZU_SUCCESS;
}
