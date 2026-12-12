#pragma once

#include <stdint.h>


#define ADDRESSABLE_MEM 0xFFFF
#define ZFLAG 0x0001
#define SFLAG 0x0002

typedef struct {
    unsigned short cflags;
    unsigned short PC;
    unsigned short reg_file[16];
} CPU;


typedef struct {
    CPU cpu;
    unsigned char ROM[ADDRESSABLE_MEM];
    unsigned char RAM[ADDRESSABLE_MEM];
    bool active;
} Device;


void run(wchar_t *bin_filaname);