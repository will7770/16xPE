.start
    # pretend we have an abi..
    addi x8, 8
    addi x9, 2

    jsra x15, .division_func

    addi x7, 2
    syscall
    kill


.division_func
    mov x10, x0 
    .loop
        sub x8, x9
        addi x10, 1
        cmp x8, x0
        jne .loop
    mov x8, x10
    jra x15