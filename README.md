# 16xPE

![Language](https://img.shields.io/badge/Language-C-darkblue)
![Platform](https://img.shields.io/badge/Platform-Windows-blue)
![Architecture](https://img.shields.io/badge/Architecture-Harvard-maroon)

**16xPE** (16-bit Processor Emulator) is a simple Harvard-architecture CPU emulator and custom RISC assembler written in C.

---

## Architecture Overview

* **Architecture:** Harvard
* **Word Size:** 16-bit
* **ISA Type:** Custom RISC
* **Registers:** General-purpose registers (`x0`–`x15` )

### Syntax
* *Mnemonics* are **case-sensitive** and have the following syntax: ``mnem op1, op2``, with a newline at the end. That means ``mnem op1, op2 mnem op1, op2`` will lead to syntax error.
* *Registers* are addressed through x0-x15
> Note that x0 is reserved for constant 0 and x1 is reserved as a stack pointer
* *Labels* are defined by typing any string with a dot before it. (ex. ``.my_label``)
* *Comments* are defined by using a ``#``. Everything beyond them on the same line wont be read

> [!NOTE]
> Every program MUST include a ``kill`` instruction in some way. Executing a program without this instruction inevitably leads to undefined behaviour.
---

## Getting Started

### Prerequisites
* Windows OS
* A C compiler

### Build & Run
> [!NOTE]
> Despite this project being made for windows, msvc wont work with the default makefile. Make sure to change it


> Download windows executable OR
```bash
# Clone the repository
git clone https://github.com/will7770/16xPE.git
cd 16xPE

# Compile the project (edit the makefile if you need)
make

# Assemble (-a flag makes the program assemble your file. -o flag specifies output file)
.\bin\16xPE.exe .\example_multiplication.asm -a -o multiplication.bin
# Execute binary (-e flag executes the file)
.\bin\16xPE.exe .\multiplication.bin -e
```

---

## Code Example

A program that counts from 0 to 10 and halts execution:

```nasm

addi x2, 0      # Initialize counter (x2 = 0)
addi x3, 10     # Set loop limit (x3 = 10)
addi x4, 1      # Increment step (x4 = 1)

.loop
    cmp x3, x2
    jeq .end             # If x3 == x2, jump to 'end'
    add x2, x4           # x2 = x2 + 1
    jmp .loop            # Repeat loop

.end
    kill               # Halt CPU execution
```

---

## Instruction Set Architecture (ISA)



| Opcode | Mnemonic | Operand 1 | Operand 2 | Description |
| :---: | :--- | :---: | :---: | :--- |
| `0x00` | **`ADDI`** | `Reg` | `Imm` | Add immediate value to register |
| `0x01` | **`ADD`** | `Reg` | `Reg` | Add second register to the first |
| `0x02` | **`SUB`** | `Reg` | `Reg` | Subtract second register from first |
| `0x03` | **`MUL`** | `Reg` | `Reg` | Multiply first register by second register |
| `0x04` | **`AND`** | `Reg` | `Reg` | Bitwise AND between two registers |
| `0x05` | **`OR`** | `Reg` | `Reg` | Bitwise OR between two registers |
| `0x06` | **`SLL`** | `Reg` | `Reg` | Shift left logical |
| `0x07` | **`SRL`** | `Reg` | `Reg` | Shift right logical |
| `0x08` | **`SRA`** | `Reg` | `Reg` | Shift right arithmetic (sign-extending) |
| `0x09` | **`XOR`** | `Reg` | `Reg` | Bitwise XOR between two registers |
| `0x0A` | **`LW`** | `Reg` | `Reg` | Load word (16-bit) from data memory |
| `0x0B` | **`LB`** | `Reg` | `Reg` | Load byte (8-bit) from data memory |
| `0x0C` | **`SW`** | `Reg` | `Reg` | Store word (16-bit) to data memory |
| `0x0D` | **`SB`** | `Reg` | `Reg` | Store byte (8-bit) to data memory |
| `0x0E` | **`MOV`** | `Reg` | `Reg` | Copy value from second register to first |
| `0x0F` | **`CMP`** | `Reg` | `Reg` | Compare two registers and set cflags |
| `0x10` | **`JEQ`** | `Label` | `none` | Jump to label if equal (reads cflags) |
| `0x11` | **`JLE`** | `Label` | `none` | Jump to label if less or equal (reads cflags) |
| `0x12` | **`JL`** | `Label` | `none` | Jump to label if less (reads cflags) |
| `0x13` | **`JNE`** | `Label` | `none` | Jump to label if not equal (reads cflags) |
| `0x14` | **`JMP`** | `Label` | `none` | Unconditional jump to label |
| `0x15` | **`JSRA`** | `Register` | `Label` | Jump and save return address (next instruction) |
| `0x16` | **`JRA`** | `Register` | `none` | Jump to saved return address |
| `0x17` | **`SYSCALL`** | `none` | `none` | Trigger a system call |
| `0x18` | **`KILL`** | `none` | `none` | Halt processor execution |


---
### System Calls 

System calls are triggered via the `syscall` instruction. The syscall number is passed in register `x7`, arguments are passed in `x6` and so below. Return values are placed back into `x7`.

| ID  | Name | Arguments | Returns | Description |
| :---: | :--- | :--- | :---: | :--- |
| `0x01` | **`write`** | `x6`: address, `x5`: byte amount | `none` | Writes bytes to stdout  |
| `0x02` | **`regdump`** | `none` | `none` | Dumps every register into stdout |

---
## Roadmap

### Necessary
* [x] File reading & source loading
* [x] Lexical analysis (tokenizing characters)
* [x] Syntax & grammar validation against instruction templates
* [x] Assembler pass: translating instructions into binary machine code
* [x] Label resolution & branching support
* [x] Basic RISC instruction set 
* [x] Opcode decoding & execution loop

### Would be cool
* [x] Extended instruction set (bitwise ops, shifts, stack operations)
* [x] Syscalls

### Fully loaded
* [ ] Local labels
* [ ] Reserving memory in code
* [ ] Code segments

---

## About
This was developed as a first-year project for my uni's course. This helped me a lot with understanding what i didn't know and sharpening what i already knew.
