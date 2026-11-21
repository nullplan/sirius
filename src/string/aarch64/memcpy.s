.global memcpy
.type memcpy,%function
.global __memcpy_fwd
.type __memcpy_fwd,%function
.hidden __memcpy_fwd
memcpy:
__memcpy_fwd:
    mov x3, x0
    cmp x2, 8
    b.lo 2f
1:
    ldr x4, [x1], 8
    str x4, [x3], 8
    sub x2, x2, 8
    cmp x2, 8
    b.hs 1b
2:
    cmp x2, 0
    beq 2f
1:
    ldrb w4, [x1], 1
    strb w4, [x3], 1
    subs x2, x2, 1
    b.ne 1b
2:
    ret
.size memcpy, . - memcpy
.size __memcpy_fwd, . - __memcpy_fwd
