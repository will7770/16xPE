#pragma once

#include <stdint.h>


#define ADDRESSABLE_MEM 0x10000


typedef struct {
    unsigned short PC;
    unsigned short reg_file[8];
} CPU;


typedef struct {
    CPU cpu;
    unsigned char ROM[ADDRESSABLE_MEM];
    unsigned char RAM[ADDRESSABLE_MEM];
    bool active;
} Device;


void run(wchar_t *bin_filaname);