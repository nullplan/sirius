.global memcmp
.type memcmp,@function
memcmp:
    cmplwi %r5, 0
    beq 3f
    mtctr %r5
    addi %r6, %r3, -1
    addi %r4, %r4, -1
1:
    lbzu %r3, 1(%r6)
    lbzu %r7, 1(%r4)
    sub. %r3, %r3, %r7
    bdnzt eq, 1b
    blr
3:
    li %r3, 0
    blr
.size memcmp, . - memcmp
