.global __early_syscall
.type __early_syscall, @function
.hidden __early_syscall
__early_syscall:
    movq %rcx, %r10
    movq 8(%rsp), %rax
    syscall
    ret
.size __early_syscall, . - __early_syscall
