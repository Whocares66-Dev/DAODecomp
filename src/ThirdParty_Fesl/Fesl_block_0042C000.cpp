// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/TheaterService.h"
#include <stdio.h>
#include <string.h>
#include <new>
#include "Fesl/FeslDateTime.h"
#include "Fesl/CriticalSection.h"
#include "Fesl/DomainPartition.h"
#include "Fesl/SystemService.h"
#include "ServiceHubImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/HelloResponse.h"

void FUN_00422CF0(Fesl::DomainPartition *, Fesl::TxnPacket *);
struct FeslWrapper
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void *f3();
};
struct FeslTime
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void format(char *, int);
};
struct FeslService
{
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual void f09();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual FeslTime *f28();
    virtual FeslTime *f29();
    virtual __int64 f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35(void *);
};
struct Log
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void __cdecl f5(int, const char *, ...);
};
extern Fesl::GlobalCriticalSection DAT_00BF1DD4;
struct FeslConnection
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5(char *, int);
    virtual void f6(char *, int);
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10(char *);
};
struct FeslTimer
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6(int);
};
struct FeslState
{
    char pad0[4];
    FeslConnection *connection;
    char pad8[0xd4];
    FeslTimer *timer;
};
struct FeslManager
{
    virtual void f0();
    virtual void f1();
    virtual void f2(int, int);
};
__forceinline void Notify(FeslManager *m)
{
    m->f2(4, 0);
}
struct FeslRoot
{
    char pad[0x33c0];
    FeslManager *manager;
};
struct FeslHandler
{
    virtual FeslRoot *f0();
    FeslWrapper wrapper;
    char pad[8];
    bool initialized, enabled;
    void HandleHelloResponse(Fesl::TxnPacket *);
};
#pragma pack(push, 1)
struct TimeBuffer
{
    char first;
    int a, b, c, d, e, f, g;
    short h;
    char last;
};
struct DiffBuffer
{
    char first;
    int data[16];
};
#pragma pack(pop)
// Applies connection settings from a successful hello transaction.

// From src/ThirdParty_Fesl/0x0042C050_FUN_0042C050.cpp
// FUNCTION: 0x0042C050
void FeslHandler::HandleHelloResponse(Fesl::TxnPacket *fields)
{
    FeslState *state = (FeslState *)wrapper.f3();
    if (fields->GetStatusValue() == 0)
    {
        int contextBuf[sizeof(Fesl::HelloResponse) / sizeof(int)];
        Fesl::HelloResponse &context = *reinterpret_cast<Fesl::HelloResponse *>(contextBuf);
        new (&context) Fesl::HelloResponse(fields);
        reinterpret_cast<FeslService *>(DAT_00C1DA20)->f35(&context.currentTime);
        FeslConnection *connection = state->connection;
        connection->f5(context.theaterIp, context.theaterPort);
        connection->f6(context.messengerIp, context.messengerPort);
        int remapBuf[25];
        Fesl::DomainPartition &remap = *reinterpret_cast<Fesl::DomainPartition *>(remapBuf);
        remap.components[0][0] = 0;
        remap.components[1][0] = 0;
        remap.components[2][0] = 0;
        remap.Parse("");
        FUN_00422CF0(&remap, fields);
        state->connection->f10(remap.components[0]);
        state->timer->f6(context.timeout * 1000);
        if (enabled && !initialized)
        {
            FeslRoot *root = f0();
            FeslManager *m = root->manager;
            m->f2(4, 0);
        }
        TimeBuffer local;
        TimeBuffer utc;
        memset(&local.a, 0, 31);
        memset(&utc.a, 0, 31);
        local.first = 0;
        utc.first = 0;
        DiffBuffer diffBuf;
        diffBuf.first = 0;
        memset(diffBuf.data, 0, 64);
        char *diff = (char *)&diffBuf;
        reinterpret_cast<FeslService *>(DAT_00C1DA20)->f29()->format((char *)&local, 32);
        reinterpret_cast<FeslService *>(DAT_00C1DA20)->f28()->format((char *)&utc, 32);
        sprintf(diff, "%I64d", reinterpret_cast<FeslService *>(DAT_00C1DA20)->f30());
        reinterpret_cast<Log *>(DAT_00C1D9E8)->f5(128, "Adjusted Local Time (Local Timezone): %s\n", &local);
        reinterpret_cast<Log *>(DAT_00C1D9E8)->f5(128, "Adjusted Local Time (Server Timezone, UTC): %s\n", &utc);
        reinterpret_cast<Log *>(DAT_00C1D9E8)->f5(128, "Time Difference (Seconds): %s\n", diff);
        initialized = true;
    }
    else
        DAT_00C1DA20->ReportError(fields->GetStatusValue(), 2, 5, "Hello txn is in error.");
}

// From src/ThirdParty_Fesl/0x0042C2B0_FUN_0042C2B0.cpp
// FUNCTION: 0x0042C2B0
void __cdecl FUN_0042C2B0(void *arg, FeslHandler *object)
{
    object->HandleHelloResponse(static_cast<Fesl::TxnPacket *>(arg));
}

// From src/ThirdParty_Fesl/0x0042C2C0_FUN_0042C2C0.cpp
// FUNCTION: 0x0042C2C0
void __cdecl FUN_0042C2C0(void *value, void *userData)
{
    static_cast<Fesl::SystemService *>(userData)->HandleMemCheck(static_cast<Fesl::TxnPacket *>(value));
}

// From src/ThirdParty_Fesl/0x0042D310_ServiceHubImpl_Idle.cpp
// FUNCTION: 0x0042D310
void ServiceHubImpl::Idle()
{
    Fesl::CriticalSection &clock = DAT_00BF1DD4;
    clock.Enter();
    unsigned now = clock.GetTickCount();
    unsigned elapsed = now - lastIdleTick;
    if (elapsed > 10000 && lastIdleTick > 0)
        reinterpret_cast<Log *>(DAT_00C1D9E8)->f5(0, "ServiceHubImpl::Idle starved - %d ms\n", elapsed);
    lastIdleTick = now;
    FUN_00428900();
    Fesl::IdleListener **p = listeners;
    for (int i = 16; i; ++p, --i)
        if (*p)
        {
            unsigned tick = clock.GetTickCount();
            (*p)->Idle(tick);
        }
    clock.Leave();
}
