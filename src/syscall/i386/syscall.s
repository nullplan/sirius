.hidden __syscall_ret

.section ".text.syscall0","ax",@progbits
.global __syscall0
.type __syscall0,@function
.hidden __syscall0
__syscall0:
    movl 4(%esp), %eax
    calll *%gs:4
    movl %eax, 4(%esp)
    jmp __syscall_ret
.size __syscall0, . - __syscall0

.section ".text.syscall1","ax",@progbits
.global __syscall1
.type __syscall1,@function
.hidden __syscall1
__syscall1:
    movl %ebx, %edx
    movl 4(%esp), %ebx
    movl 8(%esp), %eax
    calll *%gs:4
    movl %edx, %ebx
    movl %eax, 4(%esp)
    jmp __syscall_ret
.size __syscall1, . - __syscall1

.section ".text.syscall2","ax",@progbits
.global __syscall2
.type __syscall2,@function
.hidden __syscall2
__syscall2:
    movl %ebx, %edx
    movl 4(%esp), %ebx
    movl 8(%esp), %ecx
    movl 12(%esp), %eax
    calll *%gs:4
    movl %edx, %ebx
    movl %eax, 4(%esp)
    jmp __syscall_ret
.size __syscall2, . - __syscall2

.section ".text.syscall3","ax",@progbits
.global __syscall3
.type __syscall3,@function
.hidden __syscall3
__syscall3:
    pushl %ebx
    movl 8(%esp), %ebx
    movl 12(%esp), %ecx
    movl 16(%esp), %edx
    movl 20(%esp), %eax
    calll *%gs:4
    movl %eax, 8(%esp)
    popl %ebx
    jmp __syscall_ret
.size __syscall3, . - __syscall3

.section ".text.syscall4","ax",@progbits
.global __syscall4
.type __syscall4,@function
.hidden __syscall4
__syscall4:
    pushl %ebx
    pushl %esi
    movl 12(%esp), %ebx
    movl 16(%esp), %ecx
    movl 20(%esp), %edx
    movl 24(%esp), %esi
    movl 28(%esp), %eax
    calll *%gs:4
    movl %eax, 12(%esp)
    popl %esi
    popl %ebx
    jmp __syscall_ret
.size __syscall4, . - __syscall4

.section ".text.syscall5","ax",@progbits
.global __syscall5
.type __syscall5,@function
.hidden __syscall5
__syscall5:
    pushl %ebx
    pushl %esi
    pushl %edi
    movl 16(%esp), %ebx
    movl 20(%esp), %ecx
    movl 24(%esp), %edx
    movl 28(%esp), %esi
    movl 32(%esp), %edi
    movl 36(%esp), %eax
    calll *%gs:4
    movl %eax, 16(%esp)
    popl %edi
    popl %esi
    popl %ebx
    jmp __syscall_ret
.size __syscall5, . - __syscall5

.section ".text.syscall6","ax",@progbits
.global __syscall6
.type __syscall6,@function
.hidden __syscall6
__syscall6:
    pushl %ebx
    pushl %esi
    pushl %edi
    pushl %ebp
    movl 20(%esp), %ebx
    movl 24(%esp), %ecx
    movl 28(%esp), %edx
    movl 32(%esp), %esi
    movl 36(%esp), %edi
    movl 40(%esp), %ebp
    movl 44(%esp), %eax
    calll *%gs:4
    movl %eax, 20(%esp)
    popl %ebp
    popl %edi
    popl %esi
    popl %ebx
    jmp __syscall_ret
.size __syscall6, . - __syscall6

