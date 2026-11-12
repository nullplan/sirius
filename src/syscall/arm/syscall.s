.syntax unified
.hidden __syscall_ret

.section ".text.syscall0","ax",%progbits
.global __syscall0
.type __syscall0, %function
.hidden __syscall0
__syscall0:
    mov ip, r7
    mov r7, r0
    svc 0
    mov r7, ip
    b __syscall_ret
.size __syscall0, . - __syscall0

.section ".text.syscall1","ax",%progbits
.global __syscall1
.type __syscall1, %function
.hidden __syscall1
__syscall1:
    mov ip, r7
    mov r7, r1
    svc 0
    mov r7, ip
    b __syscall_ret
.size __syscall1, . - __syscall1

.section ".text.syscall2","ax",%progbits
.global __syscall2
.type __syscall2, %function
.hidden __syscall2
__syscall2:
    mov ip, r7
    mov r7, r2
    svc 0
    mov r7, ip
    b __syscall_ret
.size __syscall2, . - __syscall2

.section ".text.syscall3","ax",%progbits
.global __syscall3
.type __syscall3, %function
.hidden __syscall3
__syscall3:
    mov ip, r7
    mov r7, r3
    svc 0
    mov r7, ip
    b __syscall_ret
.size __syscall3, . - __syscall3

.section ".text.syscall4","ax",%progbits
.global __syscall4
.type __syscall4, %function
.hidden __syscall4
__syscall4:
    mov ip, r7
    ldr r7, [sp]
    svc 0
    mov r7, ip
    b __syscall_ret
.size __syscall4, . - __syscall4

.section ".text.syscall5","ax",%progbits
.global __syscall5
.type __syscall5, %function
.hidden __syscall5
__syscall5:
    push {r4,r7}
    ldr r4, [sp, 8]
    ldr r7, [sp, 12]
    svc 0
    pop {r4,r7}
    b __syscall_ret
.size __syscall5, . - __syscall5

.section ".text.syscall6","ax",%progbits
.global __syscall6
.type __syscall6, %function
.hidden __syscall6
__syscall6:
    push {r4-r7}
    ldr r4, [sp, 16]
    ldr r5, [sp, 20]
    ldr r7, [sp, 24]
    svc 0
    pop {r4-r7}
    b __syscall_ret
.size __syscall6, . - __syscall6
