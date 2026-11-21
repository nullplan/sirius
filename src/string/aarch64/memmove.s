.global memmove
.type memmove,%function
memmove:
# copy backwards if src < dst < src + n ↔ 0 < dst - src < n
    subs x4, x0, x1
    b.eq 99f
    cmp x4, x2
    b.hs 98f
    add x0, x0, x2
    add x1, x1, x2
    cmp x2, 8
    b.lo 2f
1:
    ldr x3, [x1, -8]!
    str x3, [x0, -8]!
    sub x2, x2, 8
    cmp x2, 8
    b.hs 1b
2:
    cbz x2, 2f
1:
    ldrb w3, [x1, -1]!
    strb w3, [x0, -1]!
    subs x2, x2, 1
    b.ne 1b
99:
2:
    ret

98:
.hidden __memcpy_fwd
    b __memcpy_fwd
.size memmove, . - memmove
