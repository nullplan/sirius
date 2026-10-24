.global __early_syscall
.type __early_syscall, @function
.hidden __early_syscall
__early_syscall:
    mr %r0, %r9
    sc
    bnslr
    neg %r3, %r3
    blr
.size __early_syscall, . - __early_syscall
