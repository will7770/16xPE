#pragma once
#include <stdint.h>


typedef enum {
    ADDI,
    ADD,
    SUB,
    LW,
    LB,
    SW,
    SB,
    JEQ,
    JLE,
    JMP,
    SYSCALL,
    KILL,

    INSTR_END,
} INSTR;
