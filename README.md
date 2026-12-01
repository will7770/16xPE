# 16xPE
## 16x processor emulator
First project ill be doing for my uni.
The project is going to emulate the work of a CPU by executing custom assembly. Written in C with some usage of windows api

---

Things i want to get done with:
1. ~~Reading files~~
2. ~~Making tokens from characters~~
3. ~~Checking token grammar against instruction templates~~
4. ~~Translating read data into bits~~
5. Proper ~~**(basic)** instruction set~~
6. ~~Mapping bits to respective instructions~~
7. ~~Instruction execution~~
8. Convenient "syscalls"
9. Stack, labels. (function support)
10. ..?




## Instruction Set Architecture (ISA)

| Opcode | Instruction | Operand 1 | Operand 2 | Operand 3 | Description |
| :---: | :--- | :---: | :---: | :---: | :--- |
| `0x00` | **`ADDI`** | `Reg` | `Imm` | `none` | Add immediate |
| `0x01` | **`ADD`** | `Reg` | `Reg` | `none` | Add registers |
| `0x02` | **`SUB`** | `Reg` | `Reg` | `none` | Subtract |
| `0x03` | **`LW`** | `Reg` | `Reg` | `none` | Load word (16-bit) from memory |
| `0x04` | **`LB`** | `Reg` | `Reg` | `none` | Load byte (8-bit) from memory |
| `0x05` | **`SW`** | `Reg` | `Reg` | `none` | Store word (16-bit) to memory |
| `0x06` | **`SB`** | `Reg` | `Reg` | `none` | Store byte (8-bit) to memory |
| `0x07` | **`JEQ`** | `Reg` | `Reg` | `Label (tba)` | Jump if equal |
| `0x08` | **`JLE`** | `Reg` | `Reg` | `Label (tba)` | Jump if less or equal |
| `0x09` | **`JMP`** | `Label (tba)` | `none` | `none` | Unconditional jump |
| `0x0A` | **`SYSCALL`** | `none` | `none` | `none` | System call |
| `0x0B` | **`KILL`** | `none` | `none` | `none` | Halt execution |