.global _start
.type _start, @function
_start:
    xorl %ebp, %ebp
    movl %esp, %eax
    andl $-16, %esp
    addl $-16, %esp
    movl %eax, (%esp)
.hidden _start_c
    call _start_c
    ud2
.size _start, . - _start
