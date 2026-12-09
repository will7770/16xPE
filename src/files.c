#include "files.h"
#include <stdio.h>
#include <assert.h>


void get_file(const wchar_t *filename, FileMap *fm, char mode) {
    assert(mode == 'r' || mode == 'w');

    DWORD file_flags = 0;
    DWORD open_flags = 0;

    if (mode == 'w') {
        open_flags |= CREATE_ALWAYS;
        file_flags |= GENERIC_WRITE;
    }
    else {
        open_flags |= OPEN_EXISTING;
        file_flags |= GENERIC_READ;
    }

    HANDLE fd = CreateFileW(
        filename,
        file_flags,
        FILE_SHARE_READ,
        NULL,
        open_flags,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );
    if (fd == INVALID_HANDLE_VALUE) {
        DWORD dwError = GetLastError();
        wprintf(L"Could not open file %ls. Windows error code: 0x%X\n", filename, dwError);
        exit(1);
    }
    
    LARGE_INTEGER filesize;
    GetFileSizeEx(fd, &filesize);


    fm->fd = fd; fm->mapsize = filesize.QuadPart;
}


void write_to_file(FileMap *file, unsigned char *data, int size) {
    DWORD bytes_written = 0;

    BOOL res = WriteFile(
        file->fd,
        data,
        (DWORD)size,
        &bytes_written,
        NULL
    );

    if (!res) {
        DWORD dwError = GetLastError();
        wprintf(L"Could not write to file. Windows error code: 0x%X\n", dwError);
        return;
    }
}


int read_file_into(FileMap *file, unsigned char *dst, unsigned int bufsize) {
    DWORD read;

    bool res = ReadFile(file->fd, dst, bufsize, &read, NULL);

    if (!res) {
        DWORD dwError = GetLastError();
        wprintf(L"Could not read file. Windows error code: 0x%X\n", dwError);
        return 0;
    }

    return read;
}


void close_file(FileMap *fm) {
    CloseHandle(fm->fd);
}