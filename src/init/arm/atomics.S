#if __ARM_ARCH < 7
.syntax unified
.section ".bss.a_gettp_ptr","aw",%nobits
.global __a_gettp_ptr
.type __a_gettp_ptr, %object
.hidden __a_gettp_ptr
.balign 4
__a_gettp_ptr: .skip 4
.size __a_gettp_ptr, . - __a_gettp_ptr

.section ".data.a_barrier_ptr","aw",%progbits
.global __a_barrier_ptr
.type __a_barrier_ptr, %object
.hidden __a_barrier_ptr
.balign 4
__a_barrier_ptr: .word __a_barrier_dummy
.size __a_barrier_ptr, . - __a_barrier_ptr

.section ".data.a_cas_ptr","aw",%progbits
.global __a_cas_ptr
.type __a_cas_ptr, %object
.hidden __a_cas_ptr
.balign 4
__a_cas_ptr: .word __a_cas_dummy
.size __a_cas_ptr, . - __a_cas_ptr

.section ".text.a_barrier_dummy","ax",%progbits
.type __a_barrier_dummy, %function
__a_barrier_dummy:
    bx lr
.size __a_barrier_dummy, . - __a_barrier_dummy

.section ".text.a_cas_dummy","ax",%progbits
.type __a_cas_dummy,%function
__a_cas_dummy:
@ input: r0 - oldval, r1 - newval, r2 - ptr
@ output: r0 = 0 iff exchange took place
@ clobbered: r3, ip
    ldr r3, [r2]
    subs r0, r3
    streq r1, [r2]
    bx lr
.size __a_cas_dummy, . - __a_cas_dummy

.section ".text.a_barrier_old","ax",%progbits
.global __a_barrier_old
.type __a_barrier_old, %function
__a_barrier_old:
    push {r0-r3,ip,lr}
    mov r0, 0
    mov r1, 0
    mov r2, sp
    ldr r3, =0xffff0fc0
#if __ARM_ARCH == 4
    mov lr, pc
    bx r3
    pop {r0-r3,ip,lr}
    bx lr
#else
    blx r3
    pop {r0-r3,ip,pc}
#endif
.size __a_barrier_old, . - __a_barrier_old

.arch armv7-a
.eabi_attribute Tag_CPU_arch, 0
.eabi_attribute Tag_FP_arch, 0
.eabi_attribute Tag_THUMB_ISA_use, 0
.section ".text.a_barrier_v6","ax",%progbits
.global __a_barrier_v6
.type __a_barrier_v6, %function
.hidden __a_barrier_v6
__a_barrier_v6:
    mcr p15, 0, r0, c7, c10, 5
    bx lr
.size __a_barrier_v6, . - __a_barrier_v6

.section ".text.a_barrier_v7","ax",%progbits
.global __a_barrier_v7
.type __a_barrier_v7, %function
.hidden __a_barrier_v7
__a_barrier_v7:
    dmb ish
    bx lr
.size __a_barrier_v7, . - __a_barrier_v7

@ the next two functions are exactly identical except for the barrier instruction
.section ".text.a_cas_v6","ax",%progbits
.global __a_cas_v6
.type __a_cas_v6, %function
.hidden __a_cas_v6
__a_cas_v6:
@ input: r0 - oldval, r1 - newval, r2 - ptr
@ output: r0 = 0 iff exchange took place
@ clobbered: r3, ip
    mov r3, r0
    mcr p15, 0, r0, c7, c10, 5
1:
    ldrex r0, [r2]
    subs r0, r3
    strexeq r0, r1, [r2]
    teqeq r0, 0
    beq 1b
    mcr p15, 0, r0, c7, c10, 5
    bx lr
.size __a_cas_v6, . - __a_cas_v6

.section ".text.a_cas_v7","ax",%progbits
.global __a_cas_v7
.type __a_cas_v7, %function
.hidden __a_cas_v7
__a_cas_v7:
@ input: r0 - oldval, r1 - newval, r2 - ptr
@ output: r0 = 0 iff exchange took place
@ clobbered: r3, ip
    mov r3, r0
    dmb ish
1:
    ldrex r0, [r2]
    subs r0, r3
    strexeq r0, r1, [r2]
    teqeq r0, 0
    beq 1b
    dmb ish
    bx lr
.size __a_cas_v7, . - __a_cas_v7

.section ".text.a_gettp_v6","ax",%progbits
.global __a_gettp_v6
.type __a_gettp_v6, %function
.hidden __a_gettp_v6
__a_gettp_v6:
    mrc p15, 0, r0, c13, c0, 3
    bx lr
.size __a_gettp_v6, . - __a_gettp_v6
#endif
