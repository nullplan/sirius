#ifndef WCHAR_H
#define WCHAR_H

#include "../../include/wchar.h"
#include <features.h>

#define UTF_START   0xC2
#define UTF_END     0xF4
hidden const unsigned __utftab[UTF_END - UTF_START + 1];

/* in ASCII mode, I need a way to encode the high bytes to Unicode such that ctype remains consistent.
 * To this end, I use the "code unit" mechanism, in which I encode each high byte to a different
 * code point in the range of the surrogates, because the wctype functions have to have holes there, too.
 */
#define TO_CODEUNIT(x)  (0xdfff & ((signed char)(x)))
#define IS_CODEUNIT(x)  ((x) - 0xdf80u < 0x80u)
#define FROM_CODEUNIT(x) ((x) & 0xff)

#endif
