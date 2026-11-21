.syntax unified
.section ".text.aeabi_memcpy4","ax",%progbits
.global __aeabi_memcpy8
.type __aeabi_memcpy8,%function
.global __aeabi_memcpy4
.type __aeabi_memcpy4,%function
.global __memcpy_fwd4
.type __memcpy_fwd4,%function
.hidden __memcpy_fwd4
__aeabi_memcpy8:
__aeabi_memcpy4:
__memcpy_fwd4:
    cmp r2, 4
    blo 2f
1:
    ldr r3, [r1], 4
    str r3, [r0], 4
    sub r2, 4
    cmp r2, 4
    bhs 1b
2:
    cmp r2, 0
    beq 2f
1:
    ldrb r3, [r1], 1
    strb r3, [r0], 1
    subs r2, 1
    bne 1b
2:
    bx lr
.size __aeabi_memcpy8, . - __aeabi_memcpy8
.size __aeabi_memcpy4, . - __aeabi_memcpy4
.size __memcpy_fwd4, . - __memcpy_fwd4

.section ".text.aeabi_memcpy","ax",%progbits
.global __aeabi_memcpy
.type __aeabi_memcpy,%function
.global __memcpy_fwd
.type __memcpy_fwd,%function
.hidden __memcpy_fwd
__aeabi_memcpy:
__memcpy_fwd:
    eor r3, r0, r1
    tst r3, 3
    bne .Lbytewise
    cmp r2, 8
    blo .Lbytewise
    rsb r3, r0, 0
    ands r3, 3
    beq 2f
    sub r2, r3
1:
    ldrb ip, [r1], 1
    strb ip, [r0], 1
    subs r3, 1
    bne 1b
1:
    ldr r3, [r1], 4
    str r3, [r0], 4
    sub r2, 4
    cmp r2, 4
    bhs 1b

.Lbytewise:
    cmp r2, 0
    beq 2f
1:
    ldrb r3, [r1], 1
    strb r3, [r0], 1
    subs r2, 1
    bne 1b
2:
    bx lr

