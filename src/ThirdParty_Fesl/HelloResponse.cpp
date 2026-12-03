// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/TelemetryManagerImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/HelloResponse.h"
#include "Fesl/SystemService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "ServiceHubImpl.h"
#include "DirtySDK/TagField.h"
#include "DirtySDK/TelemApi.h"



__forceinline Fesl::FeslDate::FeslDate() : month(1), day(1), year(0x7b2)
{
}

__forceinline Fesl::FeslDateTime::FeslDateTime() : hour(0), minute(0), second(0)
{
}

static __forceinline void ReadSettingString(Fesl::TxnPacket *owner, const char *key, char *dst, int size)
{
    unsigned char *p = owner->Find(key);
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

extern void *DAT_00bf1178;
extern void *DAT_00bf1840;
extern const char *DAT_00bf1844;
extern int DAT_00bf1848;
extern void *DAT_00bf184c;
extern const char *DAT_00bf1850;
extern int DAT_00bf1854;
extern void *DAT_00bf1858;
extern const char *DAT_00bf185c;
extern int DAT_00bf1860;
extern void *DAT_00bf1864;
extern const char *DAT_00bf1868;
extern int DAT_00bf186c;
extern void *DAT_00bf1870;
extern const char *DAT_00bf1874;
extern int DAT_00bf1878;
extern void *DAT_00bf187c;
extern const char *DAT_00bf1880;
extern int DAT_00bf1884;
extern bool DAT_00c1d9f2;

// The "fsys" command table (Hello, Ping, Goodbye, Suicide, MemCheck, GetPingSites), filled once.
// FUNCTION: 0x00422740
void Fesl::SystemService::FUN_00422740()
{
    if (!DAT_00c1d9f2)
    {
        DAT_00bf1840 = DAT_00bf1178;
        DAT_00bf1844 = "Hello";
        DAT_00bf1848 = 0;
        DAT_00bf184c = DAT_00bf1178;
        DAT_00bf1850 = "Ping";
        DAT_00bf1854 = 0;
        DAT_00bf1858 = DAT_00bf1178;
        DAT_00bf185c = "Goodbye";
        DAT_00bf1860 = 0;
        DAT_00bf1864 = DAT_00bf1178;
        DAT_00bf1868 = "Suicide";
        DAT_00bf186c = 0;
        DAT_00bf1870 = DAT_00bf1178;
        DAT_00bf1874 = "MemCheck";
        DAT_00bf1878 = 0;
        DAT_00bf187c = DAT_00bf1178;
        DAT_00bf1880 = "GetPingSites";
        DAT_00bf1884 = 0;
        DAT_00c1d9f2 = true;
    }
}

// From src/ThirdParty_Fesl/0x004227E0_FUN_004227E0.cpp
// Reads connection settings and the current time from tag fields.
// FUNCTION: 0x004227E0
Fesl::HelloResponse::HelloResponse(TxnPacket *fields)
{
    owner = fields;
    unsigned char *p = owner->Find("theaterPort");
    theaterPort = p ? ReadSettingNumber(p, 0) : 0;
    p = owner->Find("messengerPort");
    messengerPort = p ? ReadSettingNumber(p, 0) : 0;
    ReadSettingString(owner, "theaterIp", theaterIp, 64);
    ReadSettingString(owner, "messengerIp", messengerIp, 64);
    ReadSettingString(owner, "addressRemapping", addressRemapping, 1024);
    p = owner->Find("activityTimeoutSecs");
    timeout = p ? ReadSettingNumber(p, 200) : 200;
    CurrentTimeText buffer = {0};
    char *time = (char *)&buffer;
    p = owner->Find("curTime");
    if (p)
        DirtySDK::TagFieldGetString(p, reinterpret_cast<unsigned char *>(time), 32, (unsigned char *)"");
    else
        time[0] = 0;
    currentTime.Parse(time);
    DAT_00C1D9E8->Printf(128, "Current Time: %s\n", time);
}
