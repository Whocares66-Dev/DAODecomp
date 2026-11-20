#include <windows.h>
#include <stdlib.h>
struct localeinfo_data { long refcount; };
struct mbcinfo_data { long refcount; };
struct locale_data { localeinfo_data *locinfo; mbcinfo_data *mbcinfo; };
extern mbcinfo_data DAT_00C15640;
extern localeinfo_data DAT_00C15B70;
void __cdecl _lock(int);
void __cdecl _unlock(int);
void __cdecl __removelocaleref(localeinfo_data*);
void __cdecl __freetlocinfo(localeinfo_data*);
#pragma optimize("s", on)
// FUNCTION: 0x008EB941
void __cdecl _free_locale(locale_data* locale) {
 if (locale) {
  if (locale->mbcinfo && InterlockedDecrement(&locale->mbcinfo->refcount) == 0 && locale->mbcinfo != &DAT_00C15640) free(locale->mbcinfo);
  if (locale->locinfo) {
   _lock(12);
   __try {
    __removelocaleref(locale->locinfo);
    if (locale->locinfo && locale->locinfo->refcount == 0 && locale->locinfo != &DAT_00C15B70) __freetlocinfo(locale->locinfo);
   } __finally { _unlock(12); }
  }
  locale->locinfo = (localeinfo_data*)0xbaadf00d;
  locale->mbcinfo = (mbcinfo_data*)0xbaadf00d;
  free(locale);
 }
}


