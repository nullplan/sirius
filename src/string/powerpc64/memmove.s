.global memmove
.type memmove,@function
memmove:
    # copy backwards if src < dst < src + n ↔ 0 < dst - src < n
    sub. %r0, %r3, %r4
    beqlr
    cmpld %r0, %r5
    bnl 99f
    add %r3, %r3, %r5
    add %r4, %r4, %r5
    mtctr %r5
1:
    lbzu %r6, -1(%r4)
    stbu %r6, -1(%r3)
    bdnz 1b
    blr
99:
.hidden __memcpy_fwd
    b __memcpy_fwd
.size memmove, . - memmove
