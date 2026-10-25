static inline uintptr_t __get_tp(void)
{
    uintptr_t (*get_tp)(void) = (uintptr_t (*)(void))0xffff0fe0;
    return get_tp();
}
