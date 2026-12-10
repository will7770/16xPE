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




void syscall_write(Device *dev) {
    CPU *cpu = &dev->cpu;
    unsigned short str_pointer = cpu->reg_file[6];
    unsigned short len_in_bytes = cpu->reg_file[5];

    for (int i = 0; i < len_in_bytes; i++) {
        printf("%d\n", dev->RAM[str_pointer + i]);
    }
}


void syscall_regdump(Device *dev) {
    for (int i = 0; i < 8; i++) {
        printf("%hu\n", dev->cpu.reg_file[i]);
    }
}


typedef void (*syscall_func)(Device *dev);
void exec_syscall(Device *dev, unsigned short buffer) {
    static const syscall_func syscalls[] = {
        [1] = syscall_write,
        [2] = syscall_regdump,
    };
    syscalls[dev->cpu.reg_file[7]](dev);
}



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


void exec_and(Device *dev, unsigned short buffer) {
    _register *reg1 = &dev->cpu.reg_file[GET_FIRST_REG(buffer)];
    _register *reg2 = &dev->cpu.reg_file[GET_SECOND_REG(buffer)];

    *reg1 &= *reg2;
}


void exec_or(Device *dev, unsigned short buffer) {
    _register *reg1 = &dev->cpu.reg_file[GET_FIRST_REG(buffer)];
    _register *reg2 = &dev->cpu.reg_file[GET_SECOND_REG(buffer)];

    *reg1 |= *reg2;
}


void exec_sll(Device *dev, unsigned short buffer) {
    _register *reg1 = &dev->cpu.reg_file[GET_FIRST_REG(buffer)];
    _register *reg2 = &dev->cpu.reg_file[GET_SECOND_REG(buffer)];

    *reg1 <<= *reg2;
}


void exec_srl(Device *dev, unsigned short buffer) {
    _register *reg1 = &dev->cpu.reg_file[GET_FIRST_REG(buffer)];
    _register *reg2 = &dev->cpu.reg_file[GET_SECOND_REG(buffer)];

    *reg1 >>= *reg2;
}


void exec_lw(Device *dev, unsigned short buffer) {
    _register *reg1 = &dev->cpu.reg_file[GET_FIRST_REG(buffer)];
    _register *reg2 = &dev->cpu.reg_file[GET_SECOND_REG(buffer)];

    memcpy(reg1, &dev->RAM[*reg2], sizeof(unsigned short));
}


void exec_sw(Device *dev, unsigned short buffer) {
    _register *reg1 = &dev->cpu.reg_file[GET_FIRST_REG(buffer)];
    _register *reg2 = &dev->cpu.reg_file[GET_SECOND_REG(buffer)];

    memcpy(&dev->RAM[*reg1], reg2, sizeof(unsigned short));
}


void exec_lb(Device *dev, unsigned short buffer) {
    _register *reg1 = &dev->cpu.reg_file[GET_FIRST_REG(buffer)];
    _register *reg2 = &dev->cpu.reg_file[GET_SECOND_REG(buffer)];

    memcpy(reg1, &dev->RAM[*reg2], sizeof(unsigned char));
}


void exec_sb(Device *dev, unsigned short buffer) {
    _register *reg1 = &dev->cpu.reg_file[GET_FIRST_REG(buffer)];
    _register *reg2 = &dev->cpu.reg_file[GET_SECOND_REG(buffer)];

    memcpy(&dev->RAM[*reg1], reg2, sizeof(unsigned char));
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
    [AND] = exec_and,
    [OR] = exec_or,
    [SLL] = exec_sll,
    [SRL] = exec_srl,
    [LW] = exec_lw,
    [SW] = exec_sw,
    [LB] = exec_lb,
    [SB] = exec_sb,
    [JEQ] = exec_jeq,
    [JLE] = exec_jle,
    [JMP] = exec_jmp,
    [KILL] = exec_kill,
    [SYSCALL] = exec_syscall,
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
}