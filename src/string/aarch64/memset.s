.global memset
.type memset,%function
memset:
    and w1, w1, 0xff
    mov x3, x0
    mov w4, 0x01010101
    mul w1, w1, w4
    orr x1, x1, x1, lsl 32
    add x3, x0, x2
    cmp x2, 255
    b.hs 2f
    # small case
    cbz x2, 1f
    strb w1, [x0]
    strb w1, [x3, -1]
    cmp x2, 3
    b.lo 1f
    strh w1, [x0, 1]
    strh w1, [x3, -3]
    cmp x2, 7
    b.lo 1f
    str w1, [x0, 3]
    str w1, [x3, -7]
    cmp x2, 15
    b.lo 1f
    str x1, [x0, 7]
    str x1, [x3, -15]
    cmp x2, 31
    b.lo 1f
    str x1, [x0, 15]
    str x1, [x0, 23]
    str x1, [x3, -31]
    str x1, [x3, -23]
    cmp x2, 63
    b.lo 1f
    str x1, [x0, 31]
    str x1, [x0, 39]
    str x1, [x0, 47]
    str x1, [x0, 55]
    str x1, [x3, -63]
    str x1, [x3, -55]
    str x1, [x3, -47]
    str x1, [x3, -39]
    cmp x2, 127
    b.lo 1f
    str x1, [x0, 63]
    str x1, [x0, 71]
    str x1, [x0, 79]
    str x1, [x0, 87]
    str x1, [x0, 95]
    str x1, [x0, 103]
    str x1, [x0, 111]
    str x1, [x0, 119]
    str x1, [x3, -127]
    str x1, [x3, -119]
    str x1, [x3, -111]
    str x1, [x3, -103]
    str x1, [x3, -95]
    str x1, [x3, -87]
    str x1, [x3, -79]
    str x1, [x3, -71]
1:
    ret

2:  # large case
    str x1, [x0]
    str x1, [x0, 8]
    str x1, [x0, 16]
    str x1, [x0, 24]
    str x1, [x0, 32]
    str x1, [x0, 40]
    str x1, [x0, 48]
    str x1, [x0, 56]
    str x1, [x3, -64]
    str x1, [x3, -56]
    str x1, [x3, -48]
    str x1, [x3, -40]
    str x1, [x3, -32]
    str x1, [x3, -24]
    str x1, [x3, -16]
    str x1, [x3, -8]
    add x4, x0, 64
    and x4, x4, -64
1:
    str x1, [x4]
    str x1, [x4, 8]
    str x1, [x4, 16]
    str x1, [x4, 24]
    str x1, [x4, 32]
    str x1, [x4, 40]
    str x1, [x4, 48]
    str x1, [x4, 56]
    add x4, x4, 64
    cmp x4, x3
    b.lo 1b
    ret
.size memset, .-memset
