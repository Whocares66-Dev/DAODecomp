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

#include "Fesl/LegacyCommand.h"

namespace Fesl
{
extern const char *g_fsysDomain;
extern LegacyCommand g_fsysCmdHello;
extern LegacyCommand g_fsysCmdPing;
extern LegacyCommand g_fsysCmdGoodbye;
extern LegacyCommand g_fsysCmdSuicide;
extern LegacyCommand g_fsysCmdMemCheck;
extern LegacyCommand g_fsysCmdGetPingSites;
extern bool g_fsysCommandsInitialized;
} // namespace Fesl

// The "fsys" command table (Hello, Ping, Goodbye, Suicide, MemCheck, GetPingSites), filled once.
// FUNCTION: 0x00422740
void Fesl::SystemService::FUN_00422740()
{
    if (!g_fsysCommandsInitialized)
    {
        g_fsysCmdHello.context = g_fsysDomain;
        g_fsysCmdHello.name = "Hello";
        g_fsysCmdHello.code = 0;
        g_fsysCmdPing.context = g_fsysDomain;
        g_fsysCmdPing.name = "Ping";
        g_fsysCmdPing.code = 0;
        g_fsysCmdGoodbye.context = g_fsysDomain;
        g_fsysCmdGoodbye.name = "Goodbye";
        g_fsysCmdGoodbye.code = 0;
        g_fsysCmdSuicide.context = g_fsysDomain;
        g_fsysCmdSuicide.name = "Suicide";
        g_fsysCmdSuicide.code = 0;
        g_fsysCmdMemCheck.context = g_fsysDomain;
        g_fsysCmdMemCheck.name = "MemCheck";
        g_fsysCmdMemCheck.code = 0;
        g_fsysCmdGetPingSites.context = g_fsysDomain;
        g_fsysCmdGetPingSites.name = "GetPingSites";
        g_fsysCmdGetPingSites.code = 0;
        g_fsysCommandsInitialized = true;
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
