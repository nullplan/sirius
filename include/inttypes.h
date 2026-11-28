#ifndef __INTTYPES_H
#define __INTTYPES_H

#include <stdint.h>
#include <sirius/features.h>
#include <sirius/types/wchar_t.h>

#ifdef __cplusplus
extern "C" {
#endif
typedef struct { intmax_t quot, rem; } imaxdiv_t;

#define PRIb8 "w8b"
#define PRIB8 "w8B"
#define PRId8 "w8d"
#define PRIi8 "w8i"
#define PRIo8 "w8o"
#define PRIu8 "w8u"
#define PRIx8 "w8x"
#define PRIX8 "w8X"

#define PRIb16 "w16b"
#define PRIB16 "w16B"
#define PRId16 "w16d"
#define PRIi16 "w16i"
#define PRIo16 "w16o"
#define PRIu16 "w16u"
#define PRIx16 "w16x"
#define PRIX16 "w16X"

#define PRIb32 "w32b"
#define PRIB32 "w32B"
#define PRId32 "w32d"
#define PRIi32 "w32i"
#define PRIo32 "w32o"
#define PRIu32 "w32u"
#define PRIx32 "w32x"
#define PRIX32 "w32X"

#define PRIb64 "w64b"
#define PRIB64 "w64B"
#define PRId64 "w64d"
#define PRIi64 "w64i"
#define PRIo64 "w64o"
#define PRIu64 "w64u"
#define PRIx64 "w64x"
#define PRIX64 "w64X"

#define PRIbLEAST8 "w8b"
#define PRIBLEAST8 "w8B"
#define PRIdLEAST8 "w8d"
#define PRIiLEAST8 "w8i"
#define PRIoLEAST8 "w8o"
#define PRIuLEAST8 "w8u"
#define PRIxLEAST8 "w8x"
#define PRIXLEAST8 "w8X"

#define PRIbLEAST16 "w16b"
#define PRIBLEAST16 "w16B"
#define PRIdLEAST16 "w16d"
#define PRIiLEAST16 "w16i"
#define PRIoLEAST16 "w16o"
#define PRIuLEAST16 "w16u"
#define PRIxLEAST16 "w16x"
#define PRIXLEAST16 "w16X"

#define PRIbLEAST32 "w32b"
#define PRIBLEAST32 "w32B"
#define PRIdLEAST32 "w32d"
#define PRIiLEAST32 "w32i"
#define PRIoLEAST32 "w32o"
#define PRIuLEAST32 "w32u"
#define PRIxLEAST32 "w32x"
#define PRIXLEAST32 "w32X"

#define PRIbLEAST64 "w64b"
#define PRIBLEAST64 "w64B"
#define PRIdLEAST64 "w64d"
#define PRIiLEAST64 "w64i"
#define PRIoLEAST64 "w64o"
#define PRIuLEAST64 "w64u"
#define PRIxLEAST64 "w64x"
#define PRIXLEAST64 "w64X"

#define PRIbFAST8 "wf8b"
#define PRIBFAST8 "wf8B"
#define PRIdFAST8 "wf8d"
#define PRIiFAST8 "wf8i"
#define PRIoFAST8 "wf8o"
#define PRIuFAST8 "wf8u"
#define PRIxFAST8 "wf8x"
#define PRIXFAST8 "wf8X"

#define PRIbFAST16 "wf16b"
#define PRIBFAST16 "wf16B"
#define PRIdFAST16 "wf16d"
#define PRIiFAST16 "wf16i"
#define PRIoFAST16 "wf16o"
#define PRIuFAST16 "wf16u"
#define PRIxFAST16 "wf16x"
#define PRIXFAST16 "wf16X"

#define PRIbFAST32 "wf32b"
#define PRIBFAST32 "wf32B"
#define PRIdFAST32 "wf32d"
#define PRIiFAST32 "wf32i"
#define PRIoFAST32 "wf32o"
#define PRIuFAST32 "wf32u"
#define PRIxFAST32 "wf32x"
#define PRIXFAST32 "wf32X"

#define PRIbFAST64 "wf64b"
#define PRIBFAST64 "wf64B"
#define PRIdFAST64 "wf64d"
#define PRIiFAST64 "wf64i"
#define PRIoFAST64 "wf64o"
#define PRIuFAST64 "wf64u"
#define PRIxFAST64 "wf64x"
#define PRIXFAST64 "wf64X"

#define PRIbMAX "jb"
#define PRIBMAX "jB"
#define PRIdMAX "jd"
#define PRIiMAX "ji"
#define PRIoMAX "jo"
#define PRIuMAX "ju"
#define PRIxMAX "jx"
#define PRIXMAX "jX"

#define PRIbPTR "lb"
#define PRIBPTR "lB"
#define PRIdPTR "ld"
#define PRIiPTR "li"
#define PRIoPTR "lo"
#define PRIuPTR "lu"
#define PRIxPTR "lx"
#define PRIXPTR "lX"

#define SCNb8 "w8b"
#define SCNd8 "w8d"
#define SCNi8 "w8i"
#define SCNo8 "w8o"
#define SCNu8 "w8u"
#define SCNx8 "w8x"

#define SCNb16 "w16b"
#define SCNd16 "w16d"
#define SCNi16 "w16i"
#define SCNo16 "w16o"
#define SCNu16 "w16u"
#define SCNx16 "w16x"

#define SCNb32 "w32b"
#define SCNd32 "w32d"
#define SCNi32 "w32i"
#define SCNo32 "w32o"
#define SCNu32 "w32u"
#define SCNx32 "w32x"

#define SCNb64 "w64b"
#define SCNd64 "w64d"
#define SCNi64 "w64i"
#define SCNo64 "w64o"
#define SCNu64 "w64u"
#define SCNx64 "w64x"

#define SCNbLEAST8 "w8b"
#define SCNdLEAST8 "w8d"
#define SCNiLEAST8 "w8i"
#define SCNoLEAST8 "w8o"
#define SCNuLEAST8 "w8u"
#define SCNxLEAST8 "w8x"

#define SCNbLEAST16 "w16b"
#define SCNdLEAST16 "w16d"
#define SCNiLEAST16 "w16i"
#define SCNoLEAST16 "w16o"
#define SCNuLEAST16 "w16u"
#define SCNxLEAST16 "w16x"

#define SCNbLEAST32 "w32b"
#define SCNdLEAST32 "w32d"
#define SCNiLEAST32 "w32i"
#define SCNoLEAST32 "w32o"
#define SCNuLEAST32 "w32u"
#define SCNxLEAST32 "w32x"

#define SCNbLEAST64 "w64b"
#define SCNdLEAST64 "w64d"
#define SCNiLEAST64 "w64i"
#define SCNoLEAST64 "w64o"
#define SCNuLEAST64 "w64u"
#define SCNxLEAST64 "w64x"

#define SCNbFAST8 "wf8b"
#define SCNdFAST8 "wf8d"
#define SCNiFAST8 "wf8i"
#define SCNoFAST8 "wf8o"
#define SCNuFAST8 "wf8u"
#define SCNxFAST8 "wf8x"

#define SCNbFAST16 "wf16b"
#define SCNdFAST16 "wf16d"
#define SCNiFAST16 "wf16i"
#define SCNoFAST16 "wf16o"
#define SCNuFAST16 "wf16u"
#define SCNxFAST16 "wf16x"

#define SCNbFAST32 "wf32b"
#define SCNdFAST32 "wf32d"
#define SCNiFAST32 "wf32i"
#define SCNoFAST32 "wf32o"
#define SCNuFAST32 "wf32u"
#define SCNxFAST32 "wf32x"

#define SCNbFAST64 "wf64b"
#define SCNdFAST64 "wf64d"
#define SCNiFAST64 "wf64i"
#define SCNoFAST64 "wf64o"
#define SCNuFAST64 "wf64u"
#define SCNxFAST64 "wf64x"

#define SCNbMAX "jb"
#define SCNdMAX "jd"
#define SCNiMAX "ji"
#define SCNoMAX "jo"
#define SCNuMAX "ju"
#define SCNxMAX "jx"

#define SCNbPTR "lb"
#define SCNdPTR "ld"
#define SCNiPTR "li"
#define SCNoPTR "lo"
#define SCNuPTR "lu"
#define SCNxPTR "lx"

intmax_t imaxabs(intmax_t);
imaxdiv_t imaxdiv(intmax_t, intmax_t);
intmax_t strtoimax(const char *__restrict, char **__restrict, int);
uintmax_t strtoumax(const char *__restrict, char **__restrict, int);
intmax_t wcstoimax(const wchar_t *__restrict, wchar_t **__restrict, int);
uintmax_t wcstoumax(const wchar_t *__restrict, wchar_t **__restrict, int);
#ifdef __cplusplus
}
#endif
#endif
