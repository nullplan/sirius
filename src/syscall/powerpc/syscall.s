.hidden __set_errno
.section ".text.syscall0","ax",@progbits
.global __syscall0
.type __syscall0, @function
__syscall0:
    mr %r0, %r3
    sc
    bnslr
    b __set_errno
.size __syscall0, . - __syscall0

.section ".text.syscall1","ax",@progbits
.global __syscall1
.type __syscall1, @function
__syscall1:
    mr %r0, %r4
    sc
    bnslr
    b __set_errno
.size __syscall1, . - __syscall1

.section ".text.syscall2","ax",@progbits
.global __syscall2
.type __syscall2, @function
__syscall2:
    mr %r0, %r5
    sc
    bnslr
    b __set_errno
.size __syscall2, . - __syscall2

.section ".text.syscall3","ax",@progbits
.global __syscall3
.type __syscall3, @function
__syscall3:
    mr %r0, %r6
    sc
    bnslr
    b __set_errno
.size __syscall3, . - __syscall3

.section ".text.syscall4","ax",@progbits
.global __syscall4
.type __syscall4, @function
__syscall4:
    mr %r0, %r7
    sc
    bnslr
    b __set_errno
.size __syscall4, . - __syscall4

.section ".text.syscall5","ax",@progbits
.global __syscall5
.type __syscall5, @function
__syscall5:
    mr %r0, %r8
    sc
    bnslr
    b __set_errno
.size __syscall5, . - __syscall5

.section ".text.syscall6","ax",@progbits
.global __syscall6
.type __syscall6, @function
__syscall6:
    mr %r0, %r9
    sc
    bnslr
    b __set_errno
.size __syscall6, . - __syscall6
