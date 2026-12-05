// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslUnknown_0041CC30.h"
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

namespace Fesl
{
// FUNCTION: 0x0041F890
void TelemetryManagerRegistration::Shutdown()
{
    void *&manager = DAT_00C1D9E4->managers[7];
    delete static_cast<ManagerBase *>(manager);
    manager = 0;
}

// FUNCTION: 0x0041F8C0
const char *TelemetryManagerRegistration::Name()
{
    return "TelemetryManager";
}

// Allocates and initializes the telemetry manager held at offset 0xd4 (managers[7]).
// FUNCTION: 0x00429B90
void TelemetryManagerRegistration::Initialize()
{
    ServiceHubImpl *hub = DAT_00C1D9E4;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E4->managers[7] = MakeTelemetryManager(hub);
}
} // namespace Fesl
