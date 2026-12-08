addi x0, 5      # num to multiply
addi x1, 10     # multiply by
addi x2, 0      # counter
addi x3, 0      # accumulator

.loop
    add x3, x0
    addi x2, 1
    jle x2, x1, .loop  # jump back 2 instructions if counter isnt 10

addi x7, 2
syscall

kill