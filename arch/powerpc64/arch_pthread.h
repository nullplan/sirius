static inline uintptr_t __get_tp(void)
{
    register uintptr_t rv __asm__("r13");
    __asm__("" : "=r"(rv));
    return rv;
}
#define TP_OFFSET 0x7000
