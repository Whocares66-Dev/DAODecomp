// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00426A80.h"
#include "Fesl/Allocator.h"
#include "Fesl/FeslUnknown_0041E810.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>

extern Fesl::Allocator* DAT_00C1D9E0;
extern Fesl::FeslUnknown_0041E860 DAT_00BF1DD4;

static __forceinline int ConnectAries(unsigned short port, unsigned ip, DirtySDK::ProtoAriesRef* aries)
{
    return DirtySDK::ProtoAriesConnect(aries, "fesl.ea.com", ip, port);
}

__forceinline Fesl::FeslUnknown_00426A80::FeslUnknown_00426A80(int size)
{
    aries = DirtySDK::ProtoAriesCreate(size + 0x80);
    listener = 0;
    connectTime = 0;
    lastReceiveTime = 0;
    connected = false;
    timeoutEnabled = false;
    disconnectPending = false;
    timeout = 240000;
}

// FUNCTION: 0x00426A80
void Fesl::FeslUnknown_00426A80::FUN_00426A80()
{
    connectTime = 0;
    lastReceiveTime = 0;
    if (connected) {
        connected = false;
        listener->OnClosed();
    }
    DirtySDK::ProtoAriesClose(aries);
}

// FUNCTION: 0x00426AB0
void Fesl::FeslUnknown_00426A80::FUN_00426AB0(unsigned value)
{
    timeoutEnabled = true;
    timeout = 240000;
    if (value > 0)
        timeout = value;
}

// FUNCTION: 0x00426AD0
void Fesl::FeslUnknown_00426A80::FUN_00426AD0()
{
    disconnectPending = true;
}

// FUNCTION: 0x00426AE0
int Fesl::FeslUnknown_00426A80::Send(const FeslAriesPacket* packet)
{
    if (!connected)
        return -205;
    return DirtySDK::ProtoAriesSend(aries, packet->type, packet->subtype, packet->payload, packet->size);
}

// FUNCTION: 0x00426B10
int Fesl::FeslUnknown_00426A80::FUN_00426B10(FeslAriesAddress* __restrict address, bool secure)
{
    if (!aries)
        return -202;

    FeslUnknown_00426A80* __restrict state = this;
    FeslUnknown_0041E810& clock = DAT_00BF1DD4;
    unsigned now = clock.GetTickCount();
    DirtySDK::ProtoAriesRef* session = state->aries;
    state->connectTime = now;
    unsigned short port = address->port;
    int result = ConnectAries(port, address->ip, session);
    if (secure)
        DirtySDK::ProtoAriesSecure(aries, 1);
    return result;
}

// FUNCTION: 0x00426D60
Fesl::FeslUnknown_00426A80* FUN_00426D60(int size)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");

    void* memory = DAT_00C1D9E0
        ? DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::FeslUnknown_00426A80), 0)
        : malloc(sizeof(Fesl::FeslUnknown_00426A80));
    if (memory)
        return new (memory) Fesl::FeslUnknown_00426A80(size);
    return 0;
}
