// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#define threadlocaleinfostruct sdk_threadlocaleinfostruct
#define threadlocinfo sdk_threadlocinfo
#define localeinfo_struct sdk_localeinfo_struct
#define _localeinfo_struct sdk__localeinfo_struct
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#undef threadlocaleinfostruct
#undef threadlocinfo
#undef localeinfo_struct
#undef _localeinfo_struct

struct threadlocaleinfostruct {
    int unk0;
    unsigned int lc_codepage;
    int pad08[3];
    unsigned int ctype_locale;
    int pad18[6];
    unsigned short ctype_language;
    char pad32[0xac-0x32];
    int mb_cur_max;
    char padb0[0xc0-0xb0];
    long* ctype_refcount;
    unsigned short* pctype_base;
    unsigned short* pctype;
    unsigned char* pclmap;
    unsigned char* pcumap;
};
typedef threadlocaleinfostruct threadlocinfo;
struct _localeinfo_struct { threadlocinfo* locinfo; void* mbcinfo; };
typedef _localeinfo_struct localeinfo_struct;
extern unsigned short DAT_00B3A378[];
extern unsigned char DAT_00B3A800[];
extern unsigned char DAT_00B3A980[];
extern "C" void* __cdecl _malloc_crt(size_t);
extern "C" void* __cdecl _calloc_crt(size_t,size_t);
extern "C" int __cdecl __getlocaleinfo(localeinfo_struct*, int, unsigned int, unsigned int, void*);
extern "C" int __cdecl __crtGetStringTypeA(localeinfo_struct*, unsigned int, const char*, int, unsigned short*, int, int, int);
extern "C" int __cdecl __crtLCMapStringA(localeinfo_struct*, unsigned int, unsigned int, const char*, int, char*, int, int, int);

// FUNCTION: 0x008EB081
int __cdecl __init_ctype(threadlocinfo* loc)
{
    long* ref = 0;
    unsigned short* table = 0;
    unsigned char* lower = 0;
    unsigned char* upper = 0;
    char* chars = 0;
    localeinfo_struct locale = { loc, 0 };
    CPINFO cpinfo;
    int maxchar;
    unsigned short* ctype;
    unsigned short* ctypebase;
    unsigned char* lowermap;
    unsigned char* uppermap;
    int result = 0;
    if (loc->ctype_locale) {
    if (!loc->lc_codepage && __getlocaleinfo(&locale, 0, loc->ctype_language, 0x1004, &loc->lc_codepage))
        goto error;
    ref = (long*)_malloc_crt(4);
    table = (unsigned short*)_calloc_crt(0x180,2);
    lower = (unsigned char*)_calloc_crt(0x180,1);
    upper = (unsigned char*)_calloc_crt(0x180,1);
    chars = (char*)_calloc_crt(0x101,1);
    if (!ref || !table || !chars || !lower || !upper) goto error;
    *ref = 0;
    for (int i=0; i<256; ++i) chars[i] = (char)i;
    if (!GetCPInfo(loc->lc_codepage, &cpinfo) || cpinfo.MaxCharSize > 5) goto error;
    maxchar = (unsigned short)cpinfo.MaxCharSize;
    if (maxchar > 1 && cpinfo.LeadByte[0]) {
        unsigned char* p = cpinfo.LeadByte + 1;
        do {
            if (!*p) break;
            for (int i = p[-1]; i <= *p; ++i) chars[i] = ' ';
            p += 2;
        } while (p[-1]);
    }
    ctype = table + 128;
    if (!__crtGetStringTypeA(0, 1, chars, 256, ctype, loc->lc_codepage, 0, 0)) goto error;
    if (!__crtLCMapStringA(0, loc->ctype_locale, 0x100, chars+1, 255, (char*)lower+129, 255, loc->lc_codepage, 0)) goto error;
    if (!__crtLCMapStringA(0, loc->ctype_locale, 0x200, chars+1, 255, (char*)upper+129, 255, loc->lc_codepage, 0)) goto error;
    ctypebase = table+127;
    *ctypebase = 0;
    lowermap = lower+128;
    lower[127] = 0;
    upper[127] = 0;
    *lowermap = 0;
    uppermap = upper+128;
    *uppermap = 0;
    if (maxchar > 1 && cpinfo.LeadByte[0]) {
        unsigned char* p = cpinfo.LeadByte+1;
        do {
            if (!*p) break;
            for (int i = p[-1]; i <= *p; ++i) table[128+i] = 0x8000;
            p += 2;
        } while (p[-1]);
    }
    memcpy(table, table+256, 254);
    memcpy(lower, lower+256, 127);
    memcpy(upper, upper+256, 127);
    if (loc->ctype_refcount && !InterlockedDecrement(loc->ctype_refcount)) {
        free(loc->pctype_base-127);
        free(loc->pclmap-128);
        free(loc->pcumap-128);
        free(loc->ctype_refcount);
    }
    *ref = 1;
    loc->ctype_refcount = ref;
    loc->pctype = ctype;
    loc->pctype_base = ctypebase;
    loc->pclmap = lowermap;
    loc->pcumap = uppermap;
    loc->mb_cur_max = maxchar;
    free(chars);
    return 0;
error:
    free(ref);
    free(table);
    free(lower);
    free(upper);
    result = 1;
    free(chars);
    return result;
    } else {
    if (loc->ctype_refcount)
        InterlockedDecrement(loc->ctype_refcount);
    loc->ctype_refcount = 0;
    loc->pctype_base = 0;
    loc->pctype = DAT_00B3A378;
    loc->pclmap = DAT_00B3A800;
    loc->pcumap = DAT_00B3A980;
    loc->mb_cur_max = 1;
    return 0;
    }
}
