static inline _Noreturn void a_crash(void)
{
    __asm__("ud2");
    __builtin_unreachable();
}
