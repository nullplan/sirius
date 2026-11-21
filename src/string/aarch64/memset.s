.global memset
.type memset,%function
memset:
    and w1, w1, 0xff
    mov x3, x0
    mov w4, 0x01010101
    mul w1, w1, w4
    orr x1, x1, x1, lsl 32
    cmp x2, 8
    b.lo 2f
1:
    str x1, [x3], 8
    sub x2, x2, 8
    cmp x2, 8
    b.hs 1b
2:
    cbz x2, 2f
1:
    strb w1, [x3], 1
    subs x2, x2, 1
    b.ne 1b
2:
    ret
.size memset, .-memset
