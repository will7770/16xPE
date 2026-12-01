addi x0, 5      # num to multiply
addi x1, 10     # multiply by
addi x2, 1      # counter
add x3, x0      # accumulator

add x3, x0
addi x2, 1
jle x2, x1, -4  # jump back 2 instructions if counter isnt 10

kill