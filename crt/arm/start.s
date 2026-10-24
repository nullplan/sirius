.syntax unified
.global _start
.type _start, %function
_start:
    mov r0, sp
    and sp, -8
    mov fp, 0
.hidden _start_c
    b _start_c
.size _start, . - _start
