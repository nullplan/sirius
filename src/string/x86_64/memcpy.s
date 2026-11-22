.global memcpy
.type memcpy,@function
.global __memcpy_fwd
.type __memcpy_fwd,@function
.hidden __memcpy_fwd
memcpy:
__memcpy_fwd:
    movq %rdi, %rax
    movq %rdx, %rcx
    shrq $3, %rcx
    rep movsq
    movq %rdx, %rcx
    andl $7, %ecx
    rep movsb
    retq
.size __memcpy_fwd, . - __memcpy_fwd
.size memcpy, . - memcpy
