// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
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
// From src/ThirdParty_Fesl/0x0042C050_FUN_0042C050.cpp
// FUNCTION: 0x0042C050
void FeslHandler::HandleHelloResponse(Fesl::TxnPacket *fields)
{
    FeslState *state = (FeslState *)wrapper.f3();
    if (fields->GetStatusValue() == 0)
    {
        Fesl::HelloResponse context(fields);
        DAT_00C1DA20->SetServerTime(&context.currentTime);
        FeslConnection *connection = state->connection;
        connection->f5(context.theaterIp, context.theaterPort);
        connection->f6(context.messengerIp, context.messengerPort);
        Fesl::DomainPartition remap;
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
        char local[32] = {0};
        char utc[32] = {0};
        char diff[65] = {0};
        DAT_00C1DA20->GetLocalServerTime()->ToString(local, 32);
        DAT_00C1DA20->GetServerTime()->ToString(utc, 32);
        sprintf(diff, "%I64d", DAT_00C1DA20->vf30());
        DAT_00C1D9E8->Printf(128, "Adjusted Local Time (Local Timezone): %s\n", local);
        DAT_00C1D9E8->Printf(128, "Adjusted Local Time (Server Timezone, UTC): %s\n", utc);
        DAT_00C1D9E8->Printf(128, "Time Difference (Seconds): %s\n", diff);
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
        DAT_00C1D9E8->Printf(0, "ServiceHubImpl::Idle starved - %d ms\n", elapsed);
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
