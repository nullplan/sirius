.syntax unified
.section ".text.aeabi_memmove4","ax",%progbits
.global __aeabi_memmove8
.type __aeabi_memmove8,%function
.global __aeabi_memmove4
.type __aeabi_memmove4,%function
.global __aeabi_memmove
.type __aeabi_memmove,%function
__aeabi_memmove8:
__aeabi_memmove4:
# use backwards copy if src < dst < src + n ↔ 0 < dst - src < n
    subs r3, r0, r1
    bxeq lr
    cmp r3, r2
.hidden __memcpy_fwd4
    bhs __memcpy_fwd4
    tst r2, 3
    beq 2f
1:
    sub r2, 1
    ldrb r3, [r1, r2]
    strb r3, [r0, r2]
    tst r2, 3
    bne 1b
2:
    cmp r2, 4
    blo 2f
1:
    sub r2, 4
    ldr r3, [r1, r2]
    str r3, [r0, r2]
    cmp r2, 4
    bhs 1b
2:
    cmp r2, 0
    beq 2f
1:
    subs r2, 1
    ldrb r3, [r1, r2]
    strb r3, [r0, r2]
    bne 1b
2:
    bx lr
.size __aeabi_memmove8, . - __aeabi_memmove8
.size __aeabi_memmove4, . - __aeabi_memmove4

.section ".text.aeabi_memmove","ax",%progbits
.global __aeabi_memmove
.type __aeabi_memmove,%function
__aeabi_memmove:
    subs r3, r0, r1
    bxeq lr
    cmp r3, r2
.hidden __memcpy_fwd
    bhs __memcpy_fwd
    cmp r2, 8
    blo .Lbytewise
    eor r3, r0, r1
    ands r3, 3
    bne .Lbytewise
    rsb r3, r0, 0
    sub r3, r2
    ands r3, 3
    beq 2f
    sub r2, r3
1:
    sub r2, 1
    ldrb ip, [r1, r2]
    strb ip, [r0, r2]
    subs r3, 1
    bne 1b
2:
    sub r2, 4
    ldr r3, [r1, r2]
    str r3, [r0, r2]
    cmp r2, 4
    bhs 2b
.Lbytewise:
    cmp r2, 0
    beq 2f
1:
    subs r2, 1
    ldrb r3, [r1, r2]
    strb r3, [r0, r2]
    bne 1b
2:
    bx lr
.size __aeabi_memmove, . - __aeabi_memmove
