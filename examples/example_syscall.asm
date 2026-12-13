.start
    addi x1, -10    # allocate stack space
    mov x6, x1      # save start addr for future syscall

    addi x8, 9      # lim
    add x9, x0       # i

.loop
    # x10 is a buffer. add 48 and i to it to get ascii symbol
    mov x10, x0 
    addi x10, 48
    add x10, x9

    # save to mem and increment stuff
    sb x1, x10
    addi x1, 1
    addi x9, 1

    # compare and jump
    cmp x9, x8
    jle .loop

.end
    addi x7, 1
    mov x5, x9
    syscall

    kill