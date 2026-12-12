#ifndef INC_GStd_H
#define INC_GStd_H

#include "GTypes.h"
#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#if defined(GFC_CC_MSVC) && (GFC_CC_MSVC >= 1400)
#define GFC_MSVC_SAFESTRING
#include <errno.h>
#endif

#if !defined(GFC_OS_SYMBIAN) && !defined(GFC_CC_RENESAS) && !defined(GFC_OS_PS2)
#include <wchar.h>
#endif

#if !defined(GFC_OS_SYMBIAN) && !defined(GFC_CC_RENESAS) && !defined(GFC_OS_PS2) && !defined(GFC_CC_SNC)
#include <wctype.h>
#endif

#if defined(GFC_OS_WIN32)
inline char *gfc_itoa(int valArg, char *destArg, size_t destsizeArg, int radixArg)
{
#if defined(GFC_MSVC_SAFESTRING)
    _itoa_s(valArg, destArg, destsizeArg, radixArg);
    return destArg;
#else
    GUNUSED(destsizeArg);
    return itoa(valArg, destArg, radixArg);
#endif
}
#endif

inline size_t gfc_strlen(const char *strArg)
{
    return strlen(strArg);
}

inline char *gfc_strcpy(char *destArg, size_t destsizeArg, const char *srcArg)
{
#if defined(GFC_MSVC_SAFESTRING)
    strcpy_s(destArg, destsizeArg, srcArg);
    return destArg;
#else
    GUNUSED(destsizeArg);
    return strcpy(destArg, srcArg);
#endif
}

inline char *gfc_strncpy(char *destArg, size_t destsizeArg, const char *srcArg, size_t countArg)
{
#if defined(GFC_MSVC_SAFESTRING)
    strncpy_s(destArg, destsizeArg, srcArg, countArg);
    return destArg;
#else
    GUNUSED(destsizeArg);
    return strncpy(destArg, srcArg, countArg);
#endif
}

inline char *gfc_strcat(char *destArg, size_t destsizeArg, const char *srcArg)
{
#if defined(GFC_MSVC_SAFESTRING)
    strcat_s(destArg, destsizeArg, srcArg);
    return destArg;
#else
    GUNUSED(destsizeArg);
    return strcat(destArg, srcArg);
#endif
}

inline int gfc_strcmp(const char *destArg, const char *srcArg)
{
    return strcmp(destArg, srcArg);
}

int gfc_stricmp(const char *dest, const char *src);
int gfc_strnicmp(const char *dest, const char *src, size_t count);

inline size_t gfc_sprintf(char *destArg, size_t destsizeArg, const char *formatArg, ...)
{
    va_list argListVar;
    va_start(argListVar, formatArg);
    size_t retVar;
#if defined(GFC_CC_MSVC)
#if defined(GFC_MSVC_SAFESTRING)
    retVar = _vsnprintf_s(destArg, destsizeArg, _TRUNCATE, formatArg, argListVar);
    GASSERT(retVar != -1);
#else
    GUNUSED(destsizeArg);
    retVar = _vsnprintf(destArg, destsizeArg - 1, formatArg, argListVar);
    GASSERT(retVar != -1);
    destArg[destsizeArg - 1] = 0;
#endif
#else
    GUNUSED(destsizeArg);
    retVar = vsprintf(destArg, formatArg, argListVar);
    GASSERT(retVar < destsizeArg);
#endif
    va_end(argListVar);
    return retVar;
}

inline size_t gfc_vsprintf(char *destArg, size_t destsizeArg, const char *formatArg, va_list argListArg)
{
    size_t retVar;
#if defined(GFC_CC_MSVC)
#if defined(GFC_MSVC_SAFESTRING)
    destArg[0] = '\0';
    int rvVar = vsnprintf_s(destArg, destsizeArg, _TRUNCATE, formatArg, argListArg);
    if (rvVar == -1)
    {
        destArg[destsizeArg - 1] = '\0';
        retVar = destsizeArg - 1;
    }
    else
        retVar = (size_t)rvVar;
#else
    GUNUSED(destsizeArg);
    int rvVar = _vsnprintf(destArg, destsizeArg - 1, formatArg, argListArg);
    GASSERT(rvVar != -1);
    retVar = (size_t)rvVar;
    destArg[destsizeArg - 1] = 0;
#endif
#else
    GUNUSED(destsizeArg);
    retVar = (size_t)vsprintf(destArg, formatArg, argListArg);
    GASSERT(retVar < destsizeArg);
#endif
    return retVar;
}

wchar_t *gfc_wcscpy(wchar_t *dest, size_t destsize, const wchar_t *src);
wchar_t *gfc_wcscat(wchar_t *dest, size_t destsize, const wchar_t *src);
size_t gfc_wcslen(const wchar_t *str);

inline int gfc_iswspace(wchar_t cArg)
{
#if defined(GFC_OS_SYMBIAN) || defined(GFC_OS_WII) || defined(GFC_CC_RENESAS) || defined(GFC_OS_PS2) ||                \
    defined(GFC_CC_SNC)
    return ((cArg) < 128 ? isspace((char)cArg) : 0);
#else
    return iswspace(cArg);
#endif
}

inline int gfc_iswalpha(wchar_t cArg)
{
#if defined(GFC_OS_SYMBIAN) || defined(GFC_OS_WII) || defined(GFC_CC_RENESAS) || defined(GFC_OS_PS2) ||                \
    defined(GFC_CC_SNC)
    return ((cArg) < 128 ? isalpha((char)cArg) : 0);
#else
    return iswalpha(cArg);
#endif
}

inline int gfc_iswalnum(wchar_t cArg)
{
#if defined(GFC_OS_SYMBIAN) || defined(GFC_OS_WII) || defined(GFC_CC_RENESAS) || defined(GFC_OS_PS2) ||                \
    defined(GFC_CC_SNC)
    return ((cArg) < 128 ? isalnum((char)cArg) : 0);
#else
    return iswalnum(cArg);
#endif
}

inline wchar_t gfc_towlower(wchar_t cArg)
{
#if defined(GFC_OS_SYMBIAN) || defined(GFC_CC_RENESAS) || defined(GFC_OS_PS2) ||                                       \
    (defined(GFC_OS_PS3) && defined(GFC_CC_SNC))
    return (wchar_t)tolower((char)cArg);
#else
    return (wchar_t)towlower(cArg);
#endif
}

inline wchar_t gfc_towupper(wchar_t cArg)
{
#if defined(GFC_OS_SYMBIAN) || defined(GFC_CC_RENESAS) || defined(GFC_OS_PS2) ||                                       \
    (defined(GFC_OS_PS3) && defined(GFC_CC_SNC))
    return (wchar_t)toupper((char)cArg);
#else
    return (wchar_t)towupper(cArg);
#endif
}

#endif
