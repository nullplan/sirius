#include <features.h>
static inline uintptr_t __get_tp(void)
{
#if __ARM_ARCH >= 6 && (!defined __thumb__ || defined __thumb2__)
    uintptr_t rv;
    __asm__("mrc p15, 0, %0, c13, c0, 3" : "=r"(rv));
#else
#if __ARM_ARCH > 4
#define BLX "blx "
#elif defined __thumb__
#define BLX "bl __thumb_bx_"
#else
#define BLX "mov lr,pc; bx "
#endif
    register uintptr_t rv __asm__("r0");
    extern hidden size_t __a_gettp_ptr;
    __asm__(BLX "%0" : "=r"(rv) : "r"(__a_gettp_ptr) : "lr");
#endif
    return rv;
}
