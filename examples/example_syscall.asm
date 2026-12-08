.start
    addi x0, 5          # what to print
    addi x1, 0x4        # where to print
    sb x1, x0

    addi x7, 1          # syscall num
    add x6, x1
    addi x5, 1          # how much to print
    syscall

    kill