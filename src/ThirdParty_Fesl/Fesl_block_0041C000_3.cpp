#include "Physics/IPhysicsTriggerReport.h"  // verified class header (tools/adopt.py)
#include "Physics/ISimulatable.h"  // verified class header (tools/adopt.py)
#include <stdlib.h>
#include <string.h>
#include <time.h>

void operator delete(void*);
extern bool __fastcall FUN_0041D4A0(int year);

void __cdecl operator delete(void*);

namespace Physics {

}

typedef struct {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6();
    virtual void* allocate(unsigned, int);
} FeslAllocator;
extern FeslAllocator* DAT_00C1D9E0;
extern int __cdecl FID_conflict__wprintf(const char*, ...);
// Allocates through the configured FESL allocator, or falls back to malloc.

namespace Fesl {
class FeslDate { public: char pad0[4]; char month; char pad5; short year; void FUN_0041D510(char); void vfunction3();
__forceinline void SetDate(int m, char d, short y) { if ((unsigned)(m-1) <= 11) { month = (char)m; if (y >= 1900) { year = y; FUN_0041D510(d); } } }
};
}
extern "C" __int64 __cdecl _time64(__int64*);
extern "C" tm* __cdecl _localtime64(const __int64*);
// Sets the date from the local system time.

struct FeslKey_0041D960
{
	char pad0[4];
	signed char b4;
	signed char b5;
	short s6;
};

int __fastcall FUN_0041D510(char*, void*, int);
__forceinline int SetMonth(char* p, unsigned month) { if (month-1<=11) {p[4]=(char)month; return 0;} return -2; }
__forceinline int SetYear(char* p, short year) { if(year>=1900) {*(short*)(p+6)=year; return 0;} return -4; }
__forceinline int SetHour(char* p, unsigned char hour) { if(hour<=24) {p[8]=hour; return 0;} return -5; }
__forceinline int SetMinute(char* p, unsigned char minute) { if(minute<=59) {p[9]=minute; return 0;} return -6; }
__forceinline int SetSecond(char* p, unsigned char second) { if(second<=59) {p[10]=second; return 0;} return -7; }
// Validates and stores date and time fields.

class FeslClock {
public:
    int FUN_0041DB20(__time64_t in);
    void FUN_0041D9F0(int mon, unsigned char mday, unsigned short year, unsigned char hour, unsigned char min, unsigned char sec);
};

namespace Fesl {
struct FeslDate_data { char pad0[4]; char field_0x4; char field_0x5; short field_0x6; char field_0x8; char field_0x9; char field_0xA; };
class FeslDateTime { public: FeslDate_data FeslDate_data; char* FUN_0041D730(int*); void vfunction4(char*, unsigned); };
}

int _snprintf(char*, unsigned, const char*, char*, int, int, int, int, int);
// Formats the date and time as a UTC string.

// From src/ThirdParty_Fesl/0x0041CB70_FUN_0041CB70.cpp
// FUNCTION: 0x0041CB70
Physics::IPhysicsTriggerReport* Physics::IPhysicsTriggerReport::DeletingDestructor(unsigned char flags) {
    this->IPhysicsTriggerReport::~IPhysicsTriggerReport();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x0041CBB0_FUN_0041CBB0.cpp
// FUNCTION: 0x0041CBB0
Physics::ISimulatable* Physics::ISimulatable::DeletingDestructor(unsigned char flags) {
    this->ISimulatable::~ISimulatable();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x0041CE80_FUN_0041CE80.cpp
// FUNCTION: 0x0041CE80
void* __stdcall FUN_0041CE80(unsigned size, int unused) {
    if (!DAT_00C1D9E0)
        FID_conflict__wprintf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        return DAT_00C1D9E0->allocate(size, 0);
    return malloc(size);
}

// From src/ThirdParty_Fesl/0x0041D480_FUN_0041D480.cpp
// FUNCTION: 0x0041D480
int __fastcall FUN_0041D460(void* self)
{
    if (*(int*)((char*)self + 0x8) == 0 && *(int*)((char*)self + 0x10) == 0)
        return 0;
    return 1;
}

// From src/ThirdParty_Fesl/0x0041D510_FUN_0041D510.cpp
// FUNCTION: 0x0041D510
int __fastcall FUN_0041D510(char* p, void*, signed char day)
{
    int limit;
    switch (p[4]) {
    case 2:
        limit = FUN_0041D4A0(*(short*)(p + 6)) ? 29 : 28; break;
    case 4: case 6: case 9: case 11:
        limit = 30; break;
    case 1: case 3: case 5: case 7: case 8: case 10: case 12:
        limit = 31; break;
    default:
        return -2;
    }
    if (day > 0 && day <= (signed char)limit) {
        p[5] = day;
        return 0;
    }
    return -3;
}

// From src/ThirdParty_Fesl/0x0041D590_FUN_0041D590.cpp
// FUNCTION: 0x0041D590
int __stdcall FUN_0041D590(const char* text, int* month) {
    if (!_stricmp(text, "JAN")) { *month = 1; return 0; }
    if (!_stricmp(text, "FEB")) { *month = 2; return 0; }
    if (!_stricmp(text, "MAR")) { *month = 3; return 0; }
    if (!_stricmp(text, "APR")) { *month = 4; return 0; }
    if (!_stricmp(text, "MAY")) { *month = 5; return 0; }
    if (!_stricmp(text, "JUN")) { *month = 6; return 0; }
    if (!_stricmp(text, "JUL")) { *month = 7; return 0; }
    if (!_stricmp(text, "AUG")) { *month = 8; return 0; }
    if (!_stricmp(text, "SEP")) { *month = 9; return 0; }
    if (!_stricmp(text, "OCT")) { *month = 10; return 0; }
    if (!_stricmp(text, "NOV")) { *month = 11; return 0; }
    if (!_stricmp(text, "DEC")) { *month = 12; return 0; }
    return -2;
}

// From src/ThirdParty_Fesl/0x0041D730_FUN_0041D730.cpp
// FUNCTION: 0x0041D730
const char* __stdcall FUN_0041D730(const int* month)
{
    switch (*month) {
    case 1: return "JAN";
    case 2: return "FEB";
    case 3: return "MAR";
    case 4: return "APR";
    case 5: return "MAY";
    case 6: return "JUN";
    case 7: return "JUL";
    case 8: return "AUG";
    case 9: return "SEP";
    case 10: return "OCT";
    case 11: return "NOV";
    case 12: return "DEC";
    default: return 0;
    }
}

// From src/ThirdParty_Fesl/0x0041D8C0_FUN_0041D8C0.cpp
// FUNCTION: 0x0041D8C0 Fesl::FeslDate::vfunction3
void Fesl::FeslDate::vfunction3() {
    __int64 time;
    _time64(&time);
    tm* current = _localtime64(&time);
    SetDate(current->tm_mon + 1, (char)current->tm_mday, (short)(current->tm_year + 1900));
}

// From src/ThirdParty_Fesl/0x0041D960_FUN_0041D960.cpp
// FUNCTION: 0x0041D960
bool FUN_0041D960(const FeslKey_0041D960 *a, const FeslKey_0041D960 *b)
{
	if (a->s6 > b->s6)
		return true;
	if (a->s6 == b->s6)
	{
		if (a->b4 > b->b4)
			return true;
		if (a->b4 == b->b4 && a->b5 > b->b5)
			return true;
	}
	return false;
}

// From src/ThirdParty_Fesl/0x0041D9F0_FUN_0041D9F0.cpp
// FUNCTION: 0x0041D9F0
int __fastcall FUN_0041D9F0(char* p, void*, unsigned month, int day, short year, unsigned char hour, unsigned char minute, unsigned char second) {
 int result=SetMonth(p,month);
 if(!result) result=SetYear(p,year);
 if(!result) result=FUN_0041D510(p,(void*)day,day);
 if(!result) result=SetHour(p,hour);
 if(!result) result=SetMinute(p,minute);
 if(!result) result=SetSecond(p,second);
 return result;
}

// From src/ThirdParty_Fesl/0x0041DB20_FUN_0041DB20.cpp
// FUNCTION: 0x0041DB20
int FeslClock::FUN_0041DB20(__time64_t in)
{
    __time64_t t = in;
    tm* p = _gmtime64(&t);
    if (p == 0) {
        return -1;
    }
    FUN_0041D9F0(p->tm_mon + 1, (unsigned char)p->tm_mday, (unsigned short)(p->tm_year + 0x76c),
                 (unsigned char)p->tm_hour, (unsigned char)p->tm_min, (unsigned char)p->tm_sec);
    return 0;
}

// From src/ThirdParty_Fesl/0x0041DBE0_FUN_0041DBE0.cpp
// FUNCTION: 0x0041DBE0
void Fesl::FeslDateTime::vfunction4(char* param_1, unsigned param_2) {
 int local_4 = (char)FeslDate_data.field_0x4;
 _snprintf(param_1,param_2,"%3s-%02d-%4d %02d:%02d:%02d UTC",FUN_0041D730(&local_4),(char)FeslDate_data.field_0x5,(int)FeslDate_data.field_0x6,(char)FeslDate_data.field_0x8,(char)FeslDate_data.field_0x9,(char)FeslDate_data.field_0xA);
}
