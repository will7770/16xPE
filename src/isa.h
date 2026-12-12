#pragma once
#include <stdint.h>


typedef enum {
    // arithmetic
    ADDI,
    ADD,
    SUB,

    // logic
    AND,
    OR,
    SLL,
    SRL,

    // memory
    LW,
    LB,
    SW,
    SB,
    MOV,

    // branching
    CMP,
    JEQ,
    JLE,
    JMP,

    // control
    SYSCALL,
    KILL,

    INSTR_END,
} INSTR;
