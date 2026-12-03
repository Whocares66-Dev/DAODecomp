// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include <windows.h>
#include "Fesl/TelemetryManagerImpl.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "Fesl/AccountService.h"
// The SDK's winnt.h and VC8's intrin.h (through the listener lists) declare these two differently.
#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include "Fesl/ConnectionManagerImpl.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Fesl/SessionSettings.h"
#include "Fesl/TelemetryToken.h"
#include "Fesl/TxnPacketInline.h"
#include <string.h>
#include <stdio.h>

namespace DirtySDK
{
void __cdecl TelemApiUpdate(TelemApiRef *telemetry); // 0x00445900
}

const char *FUN_0041E700();
extern Fesl::ConnectionManagerImpl *DAT_00C1DA20;

#pragma pack(push, 1)
struct TelemetryValueText
{
    char first;
    int words[3];
    short tail;
    char last;
};
#pragma pack(pop)

namespace Fesl
{

// Updates the telemetry client from the idle-listener subobject.
// FUNCTION: 0x0041E520
void TelemetryManagerImpl::Idle(int)
{
    DirtySDK::TelemApiUpdate(telemetry);
}

// FUNCTION: 0x0041E530
void TelemetryManagerImpl::FUN_0041E530(char enabled)
{
    if (state == 2)
        DirtySDK::TelemApiControl(telemetry, 0x68616c74, enabled == 0, 0);
}

// FUNCTION: 0x0041E560
int TelemetryManagerImpl::FUN_0041E560(int type, int value, const char *text)
{
    if (DirtySDK::TelemApiStatus(telemetry, 0x68616c74, 0, 0) == 0)
    {
        DirtySDK::TelemApiEvent(telemetry, type, value, text);
        return 0;
    }
    return -0x44d;
}

// Formats an integer for the telemetry event.
// FUNCTION: 0x0041E5B0
__declspec(noinline) int TelemetryManagerImpl::FUN_0041E5B0(int type, int key, int value)
{
    TelemetryValueText buffer = {0};
    char *text = reinterpret_cast<char *>(&buffer);
    sprintf(text, "%d", value);
    return FUN_0041E560(type, key, text);
}

// Formats a floating-point value for the telemetry event.
// FUNCTION: 0x0041E610
__declspec(noinline) void TelemetryManagerImpl::FUN_0041E610(int type, int key, float value)
{
    TelemetryValueText buffer = {0};
    char *text = reinterpret_cast<char *>(&buffer);
    sprintf(text, "%f", value);
    FUN_0041E560(type, key, text);
}

// Enables event transmission and updates the telemetry interface state.
// FUNCTION: 0x0041E670
void TelemetryManagerImpl::vf04()
{
    DirtySDK::TelemApiControl(telemetry, 0x68616c74, 0, 0);
    unk10 = 2;
}

// FUNCTION: 0x0041E6A0
void TelemetryManagerImpl::FUN_0041E6A0()
{
    int mode = DAT_00C1DA20->FUN_00431850()->mode;
    if (mode == 0 || mode == 1)
        FUN_0041E560(0x434f4e4e, 0x45564e53, 0);
    SessionSettings *settings = DAT_00C1DA20->FUN_00431850();
    FUN_0041E560(0x48445752, 0x4c4f434c, settings->locale);
}

} // namespace Fesl

// FUNCTION: 0x0041E7B0
int FUN_0041E7B0(int type, int key, const char *text)
{
    Fesl::TelemetryManagerImpl *telemetry = static_cast<Fesl::TelemetryManagerImpl *>(DAT_00C1D9E4->managers[7]);
    if (telemetry)
        return telemetry->FUN_0041E560(type, key, text);
    return -1;
}

// FUNCTION: 0x0041E7E0
int FUN_0041E7E0(int type, int key, int value)
{
    Fesl::TelemetryManagerImpl *telemetry = static_cast<Fesl::TelemetryManagerImpl *>(DAT_00C1D9E4->managers[7]);
    if (telemetry)
        return telemetry->FUN_0041E5B0(type, key, value);
    return -1;
}

// Starts telemetry with the token the server sent and picks the local mode from the country lists.
// FUNCTION: 0x004236F0
void Fesl::TelemetryManagerImpl::FUN_004236F0(TxnPacket *response, int)
{
    int country;
    if (response->GetStatusValue())
    {
        unk14 = response->GetStatusValue();
        unk10 = 4;
        return;
    }
    TelemetryToken reply(response);
    DirtySDK::TelemApiControl(telemetry, 0x6364626c, 0, (const char *)reply.disabled);
    if (DirtySDK::TelemApiAuthorize(telemetry, (const char *)reply.token) == 0 &&
        DirtySDK::TelemApiStart(telemetry) > 0)
    {
        unk10 = 3;
        DirtySDK::TelemApiStatus(telemetry, 0x6c6f636c, (char *)&country, 4);
        if (strstr((const char *)reply.disabled, (const char *)&country))
        {
            state = 0;
            DirtySDK::TelemApiControl(telemetry, 0x68616c74, 1, 0);
        }
        else if (strstr((const char *)reply.enabled, (const char *)&country))
        {
            state = 1;
            DirtySDK::TelemApiControl(telemetry, 0x68616c74, 0, 0);
        }
        else
        {
            state = 2;
            DirtySDK::TelemApiControl(telemetry, 0x68616c74, 0, 0);
        }
        FUN_0041E560(0x48445752, 0x434e5452, (const char *)&country);
        FUN_0041E6A0();
        return;
    }
    unk14 = 99;
    unk10 = 4;
}

// Reports the operating system and available disk space.
// FUNCTION: 0x00423840
void Fesl::TelemetryManagerImpl::FUN_00423840()
{
    FUN_0041E560(0x48445752, 0x4f505359, FUN_0041E700());
    float space = 0.0f;
    LARGE_INTEGER available;
    if (GetDiskFreeSpaceExA(0, reinterpret_cast<PULARGE_INTEGER>(&available), 0, 0))
        space = static_cast<float>(available.QuadPart * 9.313225746154785e-10);
    FUN_0041E610(0x48445752, 0x48445350, space);
}

// Asks the account service for a telemetry token (the reply goes to FUN_004236F0).
// FUNCTION: 0x0042D3B0
void Fesl::TelemetryManagerImpl::vf10()
{
    unsigned char buffer[0x100];
    TxnPacket request(buffer, 0x100);
    static_cast<AccountService *>(DAT_00C1D9E4->GetService0())->vf34(&request);
    void (TelemetryManagerImpl::*method)(TxnPacket *, int) = &TelemetryManagerImpl::FUN_004236F0;
    TransactorImpl *transactor =
        reinterpret_cast<TransactorImpl *>(static_cast<AccountService *>(DAT_00C1D9E4->GetService0())->vf00());
    transactor->FUN_004305B0(&request, MemberCallback(this, method), 0, 10000);
}

// Stops telemetry and cancels this manager's pending transactions.
// FUNCTION: 0x0042EC30
void Fesl::TelemetryManagerImpl::vf18()
{
    DirtySDK::TelemApiStop(telemetry);
    if (DAT_00C1D9E4->GetService0() && static_cast<AccountService *>(DAT_00C1D9E4->GetService0())->vf00())
        reinterpret_cast<TransactorImpl *>(static_cast<AccountService *>(DAT_00C1D9E4->GetService0())->vf00())
            ->FUN_0042E390(this);
    unk10 = 2;
}
