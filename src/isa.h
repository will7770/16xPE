#pragma once
#include <stdint.h>


typedef enum {
    // arithmetic
    ADDI,
    ADD,
    SUB,
    MUL,

    // logic
    AND,
    OR,
    SLL,
    SRL,
    SRA,
    XOR,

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
    JL,
    JNE,
    JMP,
    JSRA,
    JRA,

    // control
    SYSCALL,
    KILL,

    INSTR_END,
} INSTR;
