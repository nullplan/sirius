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
.section ".text.syscall0","ax",@progbits
__syscall0:
    addis %r2, %r12, .TOC.-__syscall0@ha
    addi %r2, %r2, .TOC.-__syscall0@l
    .localentry __syscall0, . - __syscall0
    mr %r9, %r3
    ld %r12, -0x7008(%r13)
    mtctr %r12
    bctr
.size __syscall0, . - __syscall0

.section ".text.syscall1","ax",@progbits
__syscall1:
    addis %r2, %r12, .TOC.-__syscall1@ha
    addi %r2, %r2, .TOC.-__syscall1@l
    .localentry __syscall1, . - __syscall1
    mr %r9, %r4
    ld %r12, -0x7008(%r13)
    mtctr %r12
    bctr
.size __syscall1, . - __syscall1

.section ".text.syscall2","ax",@progbits
__syscall2:
    addis %r2, %r12, .TOC.-__syscall2@ha
    addi %r2, %r2, .TOC.-__syscall2@l
    .localentry __syscall2, . - __syscall2
    mr %r9, %r5
    ld %r12, -0x7008(%r13)
    mtctr %r12
    bctr
.size __syscall2, . - __syscall2

.section ".text.syscall3","ax",@progbits
__syscall3:
    addis %r2, %r12, .TOC.-__syscall3@ha
    addi %r2, %r2, .TOC.-__syscall3@l
    .localentry __syscall3, . - __syscall3
    mr %r9, %r6
    ld %r12, -0x7008(%r13)
    mtctr %r12
    bctr
.size __syscall3, . - __syscall3

.section ".text.syscall4","ax",@progbits
__syscall4:
    addis %r2, %r12, .TOC.-__syscall4@ha
    addi %r2, %r2, .TOC.-__syscall4@l
    .localentry __syscall4, . - __syscall4
    mr %r9, %r7
    ld %r12, -0x7008(%r13)
    mtctr %r12
    bctr
.size __syscall4, . - __syscall4

.section ".text.syscall5","ax",@progbits
__syscall5:
    addis %r2, %r12, .TOC.-__syscall5@ha
    addi %r2, %r2, .TOC.-__syscall5@l
    .localentry __syscall5, . - __syscall5
    mr %r9, %r8
    ld %r12, -0x7008(%r13)
    mtctr %r12
    bctr
.size __syscall5, . - __syscall5

.section ".text.syscall6","ax",@progbits
__syscall6:
    addis %r2, %r12, .TOC.-__syscall6@ha
    addi %r2, %r2, .TOC.-__syscall6@l
    .localentry __syscall6, . - __syscall6
    ld %r12, -0x7008(%r13)
    mtctr %r12
    bctr
.size __syscall6, . - __syscall6

