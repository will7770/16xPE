#include <windows.h>
#include <stdlib.h>
#include "isa.h"
#include "files.h"
#include "cpu.h"
#include <stdio.h>


typedef unsigned short _register;

#define GET_INSTRUCTION(buf) ((0xF000 & buf) >> 12)
#define GET_FIRST_REG(buf) ((0x0E00 & buf) >> 9)
#define GET_SECOND_REG(buf) ((0x01C0 & buf) >> 6)
#define GET_IMMEDIATE_U(offset, buf) (((1U << (16 - offset)) - 1) & buf)
#define GET_IMMEDIATE_S(offset, buf) ((short)((((1U << (16 - offset)) - 1) & buf) << offset) >> offset)



void exec_addi(Device *dev, unsigned short buffer) {
    _register *reg1 = &dev->cpu.reg_file[GET_FIRST_REG(buffer)];
    short i = (short)GET_IMMEDIATE_S(7, buffer);
    *reg1 += i;
}


void exec_add(Device *dev, unsigned short buffer) {
    _register *reg1 = &dev->cpu.reg_file[GET_FIRST_REG(buffer)];
    _register *reg2 = &dev->cpu.reg_file[GET_SECOND_REG(buffer)];

    *reg1 += *reg2;
}


void exec_sub(Device *dev, unsigned short buffer) {
    _register *reg1 = &dev->cpu.reg_file[GET_FIRST_REG(buffer)];
    _register *reg2 = &dev->cpu.reg_file[GET_SECOND_REG(buffer)];

    *reg1 -= *reg2;
}


void exec_lw(Device *dev, unsigned short buffer) {
    _register *reg1 = &dev->cpu.reg_file[GET_FIRST_REG(buffer)];
    _register *reg2 = &dev->cpu.reg_file[GET_SECOND_REG(buffer)];

    *reg1 = dev->RAM[*reg2];
}


void exec_sw(Device *dev, unsigned short buffer) {
    _register *reg1 = &dev->cpu.reg_file[GET_FIRST_REG(buffer)];
    _register *reg2 = &dev->cpu.reg_file[GET_SECOND_REG(buffer)];

    dev->RAM[*reg1] = *reg2;
}


void exec_jle(Device *dev, unsigned short buffer) {
    _register *reg1 = &dev->cpu.reg_file[GET_FIRST_REG(buffer)];
    _register *reg2 = &dev->cpu.reg_file[GET_SECOND_REG(buffer)];

    short offset = (short)GET_IMMEDIATE_S(10, buffer);

    if (*reg1 < *reg2) {
        dev->cpu.PC += offset - 2; // to counter pc increment
    }
}


void exec_jeq(Device *dev, unsigned short buffer) {
    _register *reg1 = &dev->cpu.reg_file[GET_FIRST_REG(buffer)];
    _register *reg2 = &dev->cpu.reg_file[GET_SECOND_REG(buffer)];

    short offset = (short)GET_IMMEDIATE_S(10, buffer);

    if (*reg1 == *reg2) {
        dev->cpu.PC += offset - 2;
    }
}


void exec_jmp(Device *dev, unsigned short buffer) {
    short offset = (short)GET_IMMEDIATE_S(4, buffer);

    dev->cpu.PC += offset - 2;
}


void exec_kill(Device *dev, unsigned short buffer) {
    dev->active = false;
}


typedef void (*exec_func)(Device *device, unsigned short buffer);
static const exec_func instruction_executors[INSTR_END] = {
    [ADDI] = exec_addi,
    [ADD] = exec_add,
    [SUB] = exec_sub,
    [LW] = exec_lw,
    [SW] = exec_sw,
    [JEQ] = exec_jeq,
    [JLE] = exec_jle,
    [JMP] = exec_jmp,
    [KILL] = exec_kill,
};



void set_program_counter(wchar_t *bin_filename, Device *dev) {
    FileMap fm = {0};

    get_file(bin_filename, &fm, 'r');
    read_file_into(&fm, dev->ROM, ADDRESSABLE_MEM);

    close_file(&fm);

    dev->cpu.PC = 0x0;
}


void run(wchar_t *bin_filaname) {
    Device dev;
    dev.cpu = (CPU){0};

    set_program_counter(bin_filaname, &dev);

    dev.active = true;
    while (dev.active) {
        unsigned short buffer;
        memcpy(&buffer, &dev.ROM[dev.cpu.PC], sizeof(unsigned short));

        INSTR instruction = GET_INSTRUCTION(buffer);
        instruction_executors[instruction](&dev, buffer);

        dev.cpu.PC += sizeof(unsigned short);
    }

    // DEBUG
    for (int i = 0; i < 8; i++) {
        printf("%hu\n", dev.cpu.reg_file[i]);
    }
}