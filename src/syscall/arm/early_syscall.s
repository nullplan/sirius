.syntax unified
.global __early_syscall
.type __early_syscall, %function
.hidden __early_syscall
__early_syscall:
    push {r4-r7}
    ldr r4, [sp, 16]
    ldr r5, [sp, 20]
    ldr r7, [sp, 24]
    svc 0
    pop {r4-r7}
    bx lr
.size __early_syscall, . - __early_syscall
