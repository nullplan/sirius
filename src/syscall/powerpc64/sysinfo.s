.section ".text.syscall_sc","ax",@progbits
.type syscall_sc, @function
syscall_sc:
    addis %r2, %r12, .TOC.-syscall_sc@ha
    addi %r2, %r2, .TOC.-syscall_sc@l
    .localentry syscall_sc, . - syscall_sc
    mr %r0, %r9
    sc
    bnslr
    .hidden __set_errno
    b __set_errno
.size syscall_sc, . - syscall_sc

.section ".text.syscall_scv","ax",@progbits
.type syscall_scv, @function
syscall_scv:
    addis %r2, %r12, .TOC.-syscall_scv@ha
    addi %r2, %r2, .TOC.-syscall_scv@l
    .localentry syscall_scv, . - syscall_scv
    mflr %r0
    std %r0, 16(%r1)
    mr %r0, %r9
    scv 0
    ld %r0, 16(%r1)
    mtlr %r0
    .hidden __syscall_ret
    b __syscall_ret
.size syscall_scv, . - syscall_scv

.section ".text.get_sysinfo","ax",@progbits
.global __get_sysinfo
.type __get_sysinfo, @function
.hidden __get_sysinfo
__get_sysinfo:
    addis %r2, %r12, .TOC.-__get_sysinfo@ha
    addi %r2, %r2, .TOC.-__get_sysinfo@l
    .localentry __get_sysinfo, . - __get_sysinfo
    ld %r4, 26*8(%r3)
    andis. %r0, %r4, 0x0010
    bne 1f
    addis %r3, %r2, syscall_sc@toc@ha
    addi %r3, %r3, syscall_sc@toc@l
    blr
1:
    addis %r3, %r2, syscall_scv@toc@ha
    addi %r3, %r3, syscall_scv@toc@l
    blr
.size __get_sysinfo, . - __get_sysinfo
