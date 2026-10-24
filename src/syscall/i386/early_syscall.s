.global __early_syscall
.type __early_syscall, @function
.hidden __early_syscall
__early_syscall:
    pushl %ebp
    pushl %esi
    pushl %edi
    pushl %ebx

    movl 20(%esp), %ebx
    movl 24(%esp), %ecx
    movl 28(%esp), %edx
    movl 32(%esp), %esi
    movl 36(%esp), %edi
    movl 40(%esp), %ebp
    movl 44(%esp), %eax
    int $0x80
    popl %ebx
    popl %edi
    popl %esi
    popl %ebp
    ret
.size __early_syscall, . - __early_syscall
