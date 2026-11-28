// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
namespace Fesl
{
class FeslDate
{
  public:
    virtual void vfunction1();
    unsigned char month, day;
    short year;
    unsigned char hour, minute, second;
    __forceinline FeslDate() : month(1), day(1), year(1970)
    {
    }
};
class FeslDateTime : public FeslDate
{
  public:
    virtual int FUN_0041DA80(char *);
    __forceinline FeslDateTime()
    {
        hour = 0;
        minute = 0;
        second = 0;
    }
};
} // namespace Fesl
class TagFieldOwner
{
  public:
    const char *FUN_0041FC40(const char *);
};
namespace DirtySDK
{
int TagFieldGetNumber(const char *, int);
int TagFieldGetString(const char *, char *, int, const char *);
} // namespace DirtySDK
struct Log
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void __cdecl f5(int, const char *, ...);
};
extern Log *DAT_00C1D9E8;
#pragma pack(push, 1)
struct TimeBuffer
{
    char first;
    int a, b, c, d, e, f, g;
    short h;
    char last;
};
#pragma pack(pop)
typedef struct
{
    TagFieldOwner *owner;
    char theaterIp[64];
    char messengerIp[64];
    char addressRemapping[1024];
    int theaterPort;
    int messengerPort;
    int timeout;
    Fesl::FeslDateTime date;
} Context;
__forceinline void ReadString(TagFieldOwner *owner, const char *key, char *dst, int size)
{
    const char *p = owner->FUN_0041FC40(key);
    if (p)
        DirtySDK::TagFieldGetString(p, dst, size, "");
    else
        *dst = 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <Fesl/Allocator.h>

extern Fesl::Allocator *DAT_00C1D9E0;

namespace Fesl
{

class FeslUnknown_0041E4B0
{
  public:
    FeslUnknown_0041E4B0();
    virtual ~FeslUnknown_0041E4B0();

    static void operator delete(void *p)
    {
        if (DAT_00C1D9E0 == 0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0 != 0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
};
} // namespace Fesl

// From src/ThirdParty_Fesl/0x004227E0_FUN_004227E0.cpp
// Reads connection settings and the current time from tag fields.
// FUNCTION: 0x004227E0
Context *__fastcall FUN_004227E0(Context *self, void *, TagFieldOwner *owner)
{
    self->date.FeslDateTime::FeslDateTime();
    self->owner = owner;
    const char *p = self->owner->FUN_0041FC40("theaterPort");
    self->theaterPort = p ? DirtySDK::TagFieldGetNumber(p, 0) : 0;
    p = self->owner->FUN_0041FC40("messengerPort");
    self->messengerPort = p ? DirtySDK::TagFieldGetNumber(p, 0) : 0;
    ReadString(self->owner, "theaterIp", self->theaterIp, 64);
    ReadString(self->owner, "messengerIp", self->messengerIp, 64);
    ReadString(self->owner, "addressRemapping", self->addressRemapping, 1024);
    p = self->owner->FUN_0041FC40("activityTimeoutSecs");
    self->timeout = p ? DirtySDK::TagFieldGetNumber(p, 200) : 200;
    TimeBuffer buffer = {0};
    char *time = (char *)&buffer;
    p = self->owner->FUN_0041FC40("curTime");
    if (p)
        DirtySDK::TagFieldGetString(p, time, 32, "");
    else
        time[0] = 0;
    self->date.FUN_0041DA80(time);
    DAT_00C1D9E8->f5(128, "Current Time: %s\n", time);
    return self;
}

// From src/ThirdParty_Fesl/0x004236A0_FUN_004236A0.cpp
// Scalar deleting destructor of FeslUnknown_0041E4B0 (vftable 0x00AE1C50, slot
// 0; calls 0x0041E4B0).
// FUNCTION: 0x004236A0 Fesl::FeslUnknown_0041E4B0::`scalar deleting destructor'
namespace Fesl
{
FeslUnknown_0041E4B0::FeslUnknown_0041E4B0()
{
}

} // namespace Fesl
