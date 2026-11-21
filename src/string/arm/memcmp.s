.syntax unified
.global memcmp
.type memcmp,%function
memcmp:
    cmp r2, 0
    beq 99f
    mov r3, r0
1:
    ldrb r0, [r3], 1
    ldrb ip, [r1], 1
    subs r0, ip
    subsne r2, 1
    bne 1b
    bx lr
99:
    mov r0, 0
    bx lr
.size memcmp, . - memcmp
