.global __early_syscall
.type __early_syscall, %function
.hidden __early_syscall
__early_syscall:
    mov x8, x6
    svc 0
    ret
.size __early_syscall, . - __early_syscall
