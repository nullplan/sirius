.global __syscall0
.global __syscall1
.global __syscall2
.global __syscall3
.global __syscall4
.global __syscall5
.global __syscall6
.type __syscall0, @function
.type __syscall1, @function
.type __syscall2, @function
.type __syscall3, @function
.type __syscall4, @function
.type __syscall5, @function
.type __syscall6, @function
.hidden __syscall0
.hidden __syscall1
.hidden __syscall2
.hidden __syscall3
.hidden __syscall4
.hidden __syscall5
.hidden __syscall6
__syscall0:
    mov %rdi, %rax
    jmp 1f
__syscall1:
    mov %rsi, %rax
    jmp 1f
__syscall2:
    mov %rdx, %rax
    jmp 1f
__syscall3:
    mov %rcx, %rax
    jmp 1f
__syscall4:
    mov %rcx, %r10
    mov %r8, %rax
    jmp 1f
__syscall5:
    mov %rcx, %r10
    mov %r9, %rax
    jmp 1f
__syscall6:
    mov %rcx, %r10
    mov 8(%rsp), %rax
1:
    syscall
    mov %rax, %rdi
.hidden __syscall_ret
    jmp __syscall_ret
