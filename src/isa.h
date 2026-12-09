#pragma once
#include <stdint.h>


typedef enum {
    ADDI,
    ADD,
    SUB,
    AND,
    OR,
    SLL,
    SRL,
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
