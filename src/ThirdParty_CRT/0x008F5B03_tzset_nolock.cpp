// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include <windows.h>
#include <stdlib.h>
#include <string.h>
extern "C" int _get_timezone(long*);
extern "C" int _get_daylight(int*);
extern "C" int _get_dstbias(long*);
extern "C" void _lock(int);
extern "C" void _unlock(int);
extern "C" char **FUN_008F6355();
extern "C" long *FUN_008F634F();
extern "C" int *FUN_008F6343();
extern "C" long *FUN_008F6349();
extern "C" unsigned int ___lc_codepage_func();
extern "C" char *_getenv_helper_nolock(const char*);
extern "C" void *_malloc_crt(size_t);
extern "C" void __cdecl _invoke_watson(const wchar_t*,const wchar_t*,const wchar_t*,unsigned int,uintptr_t);
extern TIME_ZONE_INFORMATION DAT_00c3f840;
extern int DAT_00c3f8ec, DAT_00c1628c, DAT_00c16280;
extern char *DAT_00c3f8f0;
__forceinline void SetTimezone(long value) { *FUN_008F634F()=value; }
__forceinline void SetDaylight(int value) { *FUN_008F6343()=value; }
__forceinline void SetDstbias(long value) { *FUN_008F6349()=value; }
__forceinline void CheckError(int error) { if (error != 0) _invoke_watson(0,0,0,0,0); }
// FUNCTION: 0x008F5B03
void __cdecl _tzset_nolock() {
 int negative=0; int done=0; long timezone=0; int daylight=0; long bias=0; char **names=0; char *tz; int used;
 _lock(7);
 __try {
 names=FUN_008F6355();
 CheckError(_get_timezone(&timezone));
 CheckError(_get_daylight(&daylight));
 CheckError(_get_dstbias(&bias));
 unsigned int cp=___lc_codepage_func();
 DAT_00c3f8ec=0; DAT_00c1628c=-1; DAT_00c16280=-1;
 tz=_getenv_helper_nolock("TZ");
 if (!tz || !*tz) {
 if (DAT_00c3f8f0) { free(DAT_00c3f8f0); DAT_00c3f8f0=0; }
 if (GetTimeZoneInformation(&DAT_00c3f840)!=0xffffffff) {
 DAT_00c3f8ec=1; timezone=DAT_00c3f840.Bias*60;
 if (DAT_00c3f840.StandardDate.wMonth) timezone+=DAT_00c3f840.StandardBias*60;
 if (!DAT_00c3f840.DaylightDate.wMonth || !DAT_00c3f840.DaylightBias) { daylight=0; bias=0; } else { daylight=1; bias=(DAT_00c3f840.DaylightBias-DAT_00c3f840.StandardBias)*60; }
 if (!WideCharToMultiByte(cp,0,DAT_00c3f840.StandardName,-1,names[0],63,0,&used) || used) names[0][0]=0; else names[0][63]=0;
 if (!WideCharToMultiByte(cp,0,DAT_00c3f840.DaylightName,-1,names[1],63,0,&used) || used) names[1][0]=0; else names[1][63]=0;
 }
 } else {
 if (DAT_00c3f8f0) { if (!strcmp(tz,DAT_00c3f8f0)) { done=1; goto update; } if (DAT_00c3f8f0) free(DAT_00c3f8f0); }
 DAT_00c3f8f0=(char*)_malloc_crt(strlen(tz)+1); if (DAT_00c3f8f0) { CheckError(strcpy_s(DAT_00c3f8f0,strlen(tz)+1,tz)); goto update; }
 done=1; goto update;
 }
 done=1;
update:
 SetTimezone(timezone); SetDaylight(daylight); SetDstbias(bias);
 } __finally { _unlock(7); }
 char **tzNames=names;
 if (!done) {
 if (strncpy_s(tzNames[0],64,tz,3)) _invoke_watson(0,0,0,0,0);
 tz+=3; if (*tz=='-') { negative=1; ++tz; }
 timezone=atol(tz)*3600;
 while (*tz=='+' || (*tz>='0' && *tz<='9')) ++tz;
 if (*tz==':') { ++tz; timezone+=atol(tz)*60; while (*tz>='0' && *tz<='9') ++tz; if (*tz==':') { ++tz; timezone+=atol(tz); while (*tz>='0' && *tz<='9') ++tz; } }
 if (negative) timezone=-timezone;
 daylight=*tz; if (daylight) { if (strncpy_s(tzNames[1],64,tz,3)) _invoke_watson(0,0,0,0,0); } else tzNames[1][0]=0;
 SetTimezone(timezone); SetDaylight(daylight);
 }
}

