// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00426A80.h"
#include "Fesl/Allocator.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>

extern Fesl::Allocator* DAT_00C1D9E0;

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

// FUNCTION: 0x00426AD0
void Fesl::FeslUnknown_00426A80::FUN_00426AD0()
{
    disconnectPending = true;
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
