.global memcmp
.type memcmp,%function
memcmp:
    cbz x2, 98f
    mov x3, x0
1:
    ldrb w0, [x3], 1
    ldrb w4, [x1], 1
    subs w0, w0, w4
    b.ne 99f
    subs x2, x2, 1
    b.ne 1b
98:
    mov w0, wzr
99:
    ret
.size memcmp, . - memcmp
