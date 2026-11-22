.global memcmp
.type memcmp,@function
memcmp:
    movq %rdx, %rcx
    repne cmpsb
    setbb %al
    setab %dl
    subb %dl, %al
    movsbl %al, %eax
    retq
.size memcmp, . - memcmp
