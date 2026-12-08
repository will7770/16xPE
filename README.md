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
* **Registers:** General-purpose registers (`x0`–`x7` )

### Syntax
* *Mnemonics* have the following syntax: ``mnem op1, op2, op3``, with a newline at the end. That means ``mnem op1, op2 mnem op1, op2`` will lead to syntax error.
* *Registers* are addressed through x0-x7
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
> Download windows executable OR
```bash
# Clone the repository
git clone https://github.com/will7770/16xPE.git
cd 16xPE

# Compile the project (edit the makefile if u need)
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

addi x0, 0      # Initialize counter (x0 = 0)
addi x1, 10     # Set loop limit (x1 = 10)
addi x2, 1      # Increment step (x2 = 1)

.loop
    jeq x1, x0, .end     # If x0 == x1, jump to 'end'
    add x0, x2           # x0 = x0 + 1
    jmp .loop            # Repeat loop

.end
    kill               # Halt CPU execution
```

---

## Instruction Set Architecture (ISA)

| Opcode | Mnemonic | Operand 1 | Operand 2 | Operand 3 | Description |
| :---: | :--- | :---: | :---: | :---: | :--- |
| `0x00` | **`ADDI`** | `Reg` | `Imm` | `none` | Add immediate value to register |
| `0x01` | **`ADD`** | `Reg` | `Reg` | `none` | Add second register to the first |
| `0x02` | **`SUB`** | `Reg` | `Reg` | `none` | Subtract second register from first |
| `0x03` | **`LW`** | `Reg` | `Reg` | `none` | Load word (16-bit) from data memory |
| `0x04` | **`LB`** | `Reg` | `Reg` | `none` | Load byte (8-bit) from data memory |
| `0x05` | **`SW`** | `Reg` | `Reg` | `none` | Store word (16-bit) to data memory |
| `0x06` | **`SB`** | `Reg` | `Reg` | `none` | Store byte (8-bit) to data memory |
| `0x07` | **`JEQ`** | `Reg` | `Reg` | `Label` | Jump to label if registers are equal |
| `0x08` | **`JLE`** | `Reg` | `Reg` | `Label` | Jump to label if first is less or equal |
| `0x09` | **`JMP`** | `Label` | `none` | `none` | Unconditional jump to label |
| `0x0A` | **`SYSCALL`** | `none` | `none` | `none` | Trigger a system call (doesnt work, reserved) |
| `0x0B` | **`KILL`** | `none` | `none` | `none` | Halt processor execution |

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
* [x] Basic RISC instruction set (`0x00` – `0x0B`)
* [x] Opcode decoding & execution loop

### Would be cool
* [ ] Extended instruction set (bitwise ops, shifts, stack operations)
* [ ] Syscalls

### Fully loaded
* [ ] Local labels
* [ ] Reserving memory in code
* [ ] Code segments

---

## About
This was developed as a first-year project for my uni's course. This helped me a lot with understanding what i didn't know and sharpening what i already knew.
