.global memmove
.type memmove,@function
memmove:
    # do backwards copy if src < dst < src + n
    movq %rdi, %rax
    movq %rdi, %r8
    subq %rsi, %r8
    je 98f
    cmpq %rdx, %r8
    jae 99f
    cmpq $8, %rdx
    jb 2f
1:
    subq $8, %rdx
    movq (%rsi, %rdx), %r8
    movq %r8, (%rdi, %rdx)
    subq $8, %rdx
    cmpq $8, %rdx
    jae 1b
2:
    testl %edx, %edx
    jz 98f
1:
    decl %edx
    movb (%rsi, %rdx), %r8b
    movb %r8b, (%rdi, %rdx)
    jnz 1b
98:
    retq
99:
.hidden __memcpy_fwd
    jmp __memcpy_fwd
.size memmove, . - memmove
