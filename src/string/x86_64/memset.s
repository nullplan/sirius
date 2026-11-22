.global memset
.type memset,@function
memset:
    movq %rdi, %r8
    movl %esi, %eax
    andl $0xff, %eax
    imulq .LC1(%rip), %rax
    movq %rdx, %rcx
    shrq $3, %rcx
    rep stosq
    movl %edx, %ecx
    andl $7, %ecx
    rep stosb
    movq %r8, %rax
    retq
.balign 8
.LC1: .quad 0x0101010101010101
.size memset, . - memset
