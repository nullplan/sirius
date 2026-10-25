static inline _Noreturn void a_crash(void)
{
    __asm__(".syntax unified\n\tudf 0");
    __builtin_unreachable();
}
