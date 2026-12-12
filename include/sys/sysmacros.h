#ifndef __SYS_SYSMACROS_H
#define __SYS_SYSMACROS_H
/* definitions originally from glibc
 * dev_t is a 32-bit type in the kernel. glibc has extended it
 * to 64-bits compatibly. It contains two numbers, major and minor,
 * and it contains them such that they are compatible with each prior definition.
 * The allocation is (where each letter stands for 4 bits):
 *
 * MMMMMmmmmmmMMMmm
 */

#define major(d) ((((d) >> 8) & 0xfff) | (((d) >> 32) & 0xfffff000))
#define minor(d) ((d) & 0xff | ((d) >> 12) & 0xffffff00)
#define makedev(maj, min) ((min) & 0xff | ((maj) & 0xfff) << 8 | ((min) & 0xffffff00ull) << 12 | ((maj) & 0xfffff000ull) << 32)

#endif
