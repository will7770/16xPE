#pragma once
#include <stdint.h>


typedef enum {
    ADDI,
    ADD,
    SUB,
    SUBI,
    LW,
    LB,
    SW,
    SB,
    SYSCALL,
    KILL,

    INSTR_END,
} INSTR;
