#ifndef __SIRIUS_WCHAR_LIMITS_H
#define __SIRIUS_WCHAR_LIMITS_H
#define WCHAR_WIDTH 32
#if L'\0' - 1 < 0
#define WCHAR_MIN INT32_MIN
#define WCHAR_MAX INT32_MAX
#else
#define WCHAR_MIN 0
#define WCHAR_MAX UINT32_MAX
#endif

#endif
