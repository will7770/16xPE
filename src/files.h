#pragma once

#include <windows.h>



typedef struct {
    HANDLE fd;
    long long mapsize;
} FileMap;


void get_file(const wchar_t *filename, FileMap *fm, char mode);

void close_file(FileMap *fm);

void write_to_file(FileMap *file, unsigned char *data, int size);

int read_file_into(FileMap *file, unsigned char *dst, unsigned int bufsize);