.hidden __syscall_ret

.section ".text.syscall0","ax",%progbits
.global __syscall0
.type __syscall0, %function
.hidden __syscall0
__syscall0:
    mov x8, x0
    svc 0
    b __syscall_ret
.size __syscall0, . - __syscall0

.section ".text.syscall1","ax",%progbits
.global __syscall1
.type __syscall1, %function
.hidden __syscall1
__syscall1:
    mov x8, x1
    svc 0
    b __syscall_ret
.size __syscall1, . - __syscall1

.section ".text.syscall2","ax",%progbits
.global __syscall2
.type __syscall2, %function
.hidden __syscall2
__syscall2:
    mov x8, x2
    svc 0
    b __syscall_ret
.size __syscall2, . - __syscall2

.section ".text.syscall3","ax",%progbits
.global __syscall3
.type __syscall3, %function
.hidden __syscall3
__syscall3:
    mov x8, x3
    svc 0
    b __syscall_ret
.size __syscall3, . - __syscall3

.section ".text.syscall4","ax",%progbits
.global __syscall4
.type __syscall4, %function
.hidden __syscall4
__syscall4:
    mov x8, x4
    svc 0
    b __syscall_ret
.size __syscall4, . - __syscall4

.section ".text.syscall5","ax",%progbits
.global __syscall5
.type __syscall5, %function
.hidden __syscall5
__syscall5:
    mov x8, x5
    svc 0
    b __syscall_ret
.size __syscall5, . - __syscall5

.section ".text.syscall6","ax",%progbits
.global __syscall6
.type __syscall6, %function
.hidden __syscall6
__syscall6:
    mov x8, x6
    svc 0
    b __syscall_ret
.size __syscall6, . - __syscall6
