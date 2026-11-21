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
.hidden __syscall_ret
.section ".text.syscall0","ax",@progbits
__syscall0:
    mov %rdi, %rax
    syscall
    mov %rax, %rdi
    jmp __syscall_ret
.size __syscall0, . - __syscall0
.section ".text.syscall1","ax",@progbits
__syscall1:
    mov %rsi, %rax
    syscall
    mov %rax, %rdi
    jmp __syscall_ret
.size __syscall1, . - __syscall1
.section ".text.syscall2","ax",@progbits
__syscall2:
    mov %rdx, %rax
    syscall
    mov %rax, %rdi
    jmp __syscall_ret
.size __syscall2, . - __syscall2
.section ".text.syscall3","ax",@progbits
__syscall3:
    mov %rcx, %rax
    syscall
    mov %rax, %rdi
    jmp __syscall_ret
.size __syscall3, . - __syscall3
.section ".text.syscall4","ax",@progbits
__syscall4:
    mov %rcx, %r10
    mov %r8, %rax
    syscall
    mov %rax, %rdi
    jmp __syscall_ret
.size __syscall4, . - __syscall4
.section ".text.syscall5","ax",@progbits
__syscall5:
    mov %rcx, %r10
    mov %r9, %rax
    syscall
    mov %rax, %rdi
    jmp __syscall_ret
.size __syscall5, . - __syscall5
.section ".text.syscall6","ax",@progbits
__syscall6:
    mov %rcx, %r10
    mov 8(%rsp), %rax
    syscall
    mov %rax, %rdi
    jmp __syscall_ret
.size __syscall6, . - __syscall6
