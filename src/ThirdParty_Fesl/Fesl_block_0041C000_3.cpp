#include "Physics/IPhysicsTriggerReport.h"
#include "Physics/ISimulatable.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

void operator delete(void *) throw();
extern bool __fastcall FUN_0041D4A0(int year);

void __cdecl operator delete(void *) throw();

namespace Physics
{
}

extern int __cdecl FID_conflict__wprintf(const char *, ...);
// Allocates through the configured FESL allocator, or falls back to malloc.

namespace Fesl
{
class FeslDate
{
  public:
    char pad0[4];
    char month;
    char pad5;
    short year;
    void FUN_0041D510(char);
    void vfunction3();
    __forceinline void SetDate(int m, char d, short y)
    {
        if ((unsigned)(m - 1) <= 11)
        {
            month = (char)m;
            if (y >= 1900)
            {
                year = y;
                FUN_0041D510(d);
            }
        }
    }
};
} // namespace Fesl
extern "C" __int64 __cdecl _time64(__int64 *);
extern "C" tm *__cdecl _localtime64(const __int64 *);
// Sets the date from the local system time.

struct FeslKey_0041D960
{
    char pad0[4];
    signed char b4;
    signed char b5;
    short s6;
};

int __fastcall FUN_0041D510(char *, void *, int);
__forceinline int SetMonth(char *p, unsigned month)
{
    if (month - 1 <= 11)
    {
        p[4] = (char)month;
        return 0;
    }
    return -2;
}
__forceinline int SetYear(char *p, short year)
{
    if (year >= 1900)
    {
        *(short *)(p + 6) = year;
        return 0;
    }
    return -4;
}
__forceinline int SetHour(char *p, unsigned char hour)
{
    if (hour <= 24)
    {
        p[8] = hour;
        return 0;
    }
    return -5;
}
__forceinline int SetMinute(char *p, unsigned char minute)
{
    if (minute <= 59)
    {
        p[9] = minute;
        return 0;
    }
    return -6;
}
__forceinline int SetSecond(char *p, unsigned char second)
{
    if (second <= 59)
    {
        p[10] = second;
        return 0;
    }
    return -7;
}
// Validates and stores date and time fields.

class FeslClock
{
  public:
    int FUN_0041DB20(__time64_t in);
    void FUN_0041D9F0(int mon, unsigned char mday, unsigned short year, unsigned char hour, unsigned char min,
                      unsigned char sec);
};

namespace Fesl
{
struct FeslDate_data
{
    char pad0[4];
    char field_0x4;
    char field_0x5;
    short field_0x6;
    char field_0x8;
    char field_0x9;
    char field_0xA;
};
class FeslDateTime
{
  public:
    FeslDate_data FeslDate_data;
    char *FUN_0041D730(int *);
    void vfunction4(char *, unsigned);
};
} // namespace Fesl

int _snprintf(char *, unsigned, const char *, char *, int, int, int, int, int);
// Formats the date and time as a UTC string.

struct FeslObject
{
    virtual ~FeslObject();
};
struct FUN_0041E300
{
    char pad0[4];
    FeslObject *unk04;
    char pad08[0xd4];
    FeslObject *unkDC;
    FeslObject *unkE0;
    void Remove(int value);
    void FUN_0041E330();
};

struct FeslRes
{
    virtual void v0();
    virtual void v1();
    virtual void Release(int flag);
};
struct FeslMgr
{
    char pad0[0x6c];
    FeslRes *unk6C;
    char pad70[0xc];
    FeslRes *unk7C;
    char pad80[4];
    FeslRes *unk84;
    char pad88[0x44];
    FeslObject *unkCC;
    void FUN_0041E330();
};
extern FeslMgr *DAT_00C1D9E4;

static __forceinline void FreeRes(FeslRes *&p)
{
    if (p)
        p->Release(1);
    p = 0;
}

// From src/ThirdParty_Fesl/0x0041D480_FUN_0041D480.cpp
// FUNCTION: 0x0041D480
int __fastcall FUN_0041D460(void *self)
{
    if (*(int *)((char *)self + 0x8) == 0 && *(int *)((char *)self + 0x10) == 0)
        return 0;
    return 1;
}

// From src/ThirdParty_Fesl/0x0041D9F0_FUN_0041D9F0.cpp
// FUNCTION: 0x0041D9F0
int __fastcall FUN_0041D9F0(char *p, void *, unsigned month, int day, short year, unsigned char hour,
                            unsigned char minute, unsigned char second)
{
    int result = SetMonth(p, month);
    if (!result)
        result = SetYear(p, year);
    if (!result)
        result = FUN_0041D510(p, (void *)day, day);
    if (!result)
        result = SetHour(p, hour);
    if (!result)
        result = SetMinute(p, minute);
    if (!result)
        result = SetSecond(p, second);
    return result;
}

// From src/ThirdParty_Fesl/0x0041DB20_FUN_0041DB20.cpp
// FUNCTION: 0x0041DB20
int FeslClock::FUN_0041DB20(__time64_t in)
{
    __time64_t t = in;
    tm *p = _gmtime64(&t);
    if (p == 0)
    {
        return -1;
    }
    FUN_0041D9F0(p->tm_mon + 1, (unsigned char)p->tm_mday, (unsigned short)(p->tm_year + 0x76c),
                 (unsigned char)p->tm_hour, (unsigned char)p->tm_min, (unsigned char)p->tm_sec);
    return 0;
}

// From src/ThirdParty_Fesl/0x0041DBE0_FUN_0041DBE0.cpp
// FUNCTION: 0x0041DBE0
void Fesl::FeslDateTime::vfunction4(char *param_1, unsigned param_2)
{
    int local_4 = (char)FeslDate_data.field_0x4;
    _snprintf(param_1, param_2, "%3s-%02d-%4d %02d:%02d:%02d UTC", FUN_0041D730(&local_4),
              (char)FeslDate_data.field_0x5, (int)FeslDate_data.field_0x6, (char)FeslDate_data.field_0x8,
              (char)FeslDate_data.field_0x9, (char)FeslDate_data.field_0xA);
}

// From src/ThirdParty_Fesl/0x0041E330_FUN_0041E330.cpp
// Removes the registered object and releases three owned objects.
// FUNCTION: 0x0041E330
void FUN_0041E300::FUN_0041E330()
{
    if (unkDC)
    {
        Remove(unkE0 ? (int)unkE0 + 8 : 0);
        delete unkE0;
        unkE0 = 0;
        delete unkDC;
        unkDC = 0;
        delete unk04;
        unk04 = 0;
    }
}

// From src/ThirdParty_Fesl/0x0041F700_FUN_0041F700.cpp
// Tears down the global Fesl manager's owned objects.
// FUNCTION: 0x0041F700
void FUN_0041F700()
{
    DAT_00C1D9E4->FUN_0041E330();
    FeslObject *&a = DAT_00C1D9E4->unkCC;
    if (a)
        delete a;
    a = 0;
    FreeRes(DAT_00C1D9E4->unk6C);
    FreeRes(DAT_00C1D9E4->unk7C);
    FreeRes(DAT_00C1D9E4->unk84);
}
