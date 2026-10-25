static inline _Noreturn void a_crash(void)
{
    __asm__(".long 0");
    __builtin_unreachable();
}
