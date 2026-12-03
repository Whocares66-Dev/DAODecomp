// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/TelemetryManagerImpl.h"
#include "Fesl/TelemetryManagerRegistration.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>

static __forceinline Fesl::TelemetryManagerImpl *MakeTelemetryManager(ServiceHubImpl *hub)
{
    void *p;
    if (DAT_00C1D9E0)
        p = DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::TelemetryManagerImpl), 0);
    else
        p = malloc(sizeof(Fesl::TelemetryManagerImpl));
    if (p)
        return new (p) Fesl::TelemetryManagerImpl(hub);
    return 0;
}

// Allocates and initializes the telemetry manager held at offset 0xd4 (managers[7]).
// From src/ThirdParty_Fesl/0x00429B90_FUN_00429B90.cpp
// FUNCTION: 0x00429B90
void Fesl::TelemetryManagerRegistration::Initialize()
{
    ServiceHubImpl *hub = DAT_00C1D9E4;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E4->managers[7] = MakeTelemetryManager(hub);
}
