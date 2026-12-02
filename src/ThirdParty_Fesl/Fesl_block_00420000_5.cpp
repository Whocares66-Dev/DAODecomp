// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_0041E4B0.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_004227E0.h"
#include "Fesl/FeslUnknown_00431810.h"
#include "ServiceHubImpl.h"
#include "DirtySDK/TagField.h"
#include "DirtySDK/TelemApi.h"

extern Fesl::Debug *DAT_00C1D9E8;
extern Fesl::FeslUnknown_00431810 *DAT_00C1DA20;

__forceinline Fesl::FeslUnknown_0041CC30::~FeslUnknown_0041CC30()
{
}

__forceinline Fesl::FeslDate::FeslDate() : month(1), day(1), year(0x7b2)
{
}

__forceinline Fesl::FeslDateTime::FeslDateTime() : hour(0), minute(0), second(0)
{
}

// From src/ThirdParty_Fesl/0x0041E4B0_FUN_0041E4B0.cpp
// Unregisters both interfaces and destroys the telemetry API instance.
// FUNCTION: 0x0041E4B0
Fesl::FeslUnknown_0041E4B0::~FeslUnknown_0041E4B0()
{
    FeslUnknown_0041D440 *listener = this;
    ServiceHubImpl *hub = DAT_00C1D9E4;
    int i = 0;
    do
    {
        if (hub->listeners[i] == listener)
        {
            hub->listeners[i] = 0;
            break;
        }
        ++i;
    } while (i < 16);
    DAT_00C1DA20->FUN_00433310(this);
    DirtySDK::TelemApiDestroy(telemetry);
}

static __forceinline void ReadSettingString(Fesl::FeslUnknown_0041F960 *owner, const char *key, char *dst, int size)
{
    unsigned char *p = owner->FUN_0041FC40(key);
    if (p)
        DirtySDK::TagFieldGetString(p, reinterpret_cast<unsigned char *>(dst), size, (unsigned char *)"");
    else
        *dst = 0;
}

static __forceinline int ReadSettingNumber(unsigned char *field, int fallback)
{
    return DirtySDK::TagFieldGetNumber(reinterpret_cast<const char *>(field), fallback);
}

#pragma pack(push, 1)
struct CurrentTimeText
{
    char first;
    int a, b, c, d, e, f, g;
    short h;
    char last;
};
#pragma pack(pop)

// From src/ThirdParty_Fesl/0x004227E0_FUN_004227E0.cpp
// Reads connection settings and the current time from tag fields.
// FUNCTION: 0x004227E0
Fesl::FeslUnknown_004227E0::FeslUnknown_004227E0(FeslUnknown_0041F960 *fields)
{
    owner = fields;
    unsigned char *p = owner->FUN_0041FC40("theaterPort");
    theaterPort = p ? ReadSettingNumber(p, 0) : 0;
    p = owner->FUN_0041FC40("messengerPort");
    messengerPort = p ? ReadSettingNumber(p, 0) : 0;
    ReadSettingString(owner, "theaterIp", theaterIp, 64);
    ReadSettingString(owner, "messengerIp", messengerIp, 64);
    ReadSettingString(owner, "addressRemapping", addressRemapping, 1024);
    p = owner->FUN_0041FC40("activityTimeoutSecs");
    timeout = p ? ReadSettingNumber(p, 200) : 200;
    CurrentTimeText buffer = {0};
    char *time = (char *)&buffer;
    p = owner->FUN_0041FC40("curTime");
    if (p)
        DirtySDK::TagFieldGetString(p, reinterpret_cast<unsigned char *>(time), 32, (unsigned char *)"");
    else
        time[0] = 0;
    currentTime.Parse(time);
    DAT_00C1D9E8->Printf(128, "Current Time: %s\n", time);
}

// From src/ThirdParty_Fesl/0x004236A0_FUN_004236A0.cpp
// FUNCTION: 0x004236A0 Fesl::FeslUnknown_0041E4B0::`scalar deleting destructor'

// Emitted here with the base vftables the destructor above stores.
// FUNCTION: 0x0041D440 Fesl::FeslUnknown_0041D440::`scalar deleting destructor'
// FUNCTION: 0x0041CC70 Fesl::FeslUnknown_0041CC70::`scalar deleting destructor'
