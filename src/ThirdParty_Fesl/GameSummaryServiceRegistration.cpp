// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/GameSummaryServiceRegistration.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/GameSummaryService.h"
#include "Fesl/TxnService.h"
#include "ServiceHubImpl.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>

namespace Fesl
{
// FUNCTION: 0x0041F7B0
void GameSummaryServiceRegistration::Shutdown()
{
    void *&service = DAT_00C1D9E4->services[10];
    delete static_cast<TxnService *>(service);
    service = 0;
}

// FUNCTION: 0x0041F7E0
const char *GameSummaryServiceRegistration::Name()
{
    return "GameSummaryService";
}
} // namespace Fesl

// Creates a 12-byte object through the FESL allocator.
// FUNCTION: 0x00427DB0
Fesl::GameSummaryService *FUN_00427DB0(ServiceHubImpl *param)
{
    void *mem;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        mem = DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::GameSummaryService), 0);
    else
        mem = malloc(sizeof(Fesl::GameSummaryService));
    if (mem)
        return new (mem) Fesl::GameSummaryService(param);
    return 0;
}

namespace Fesl
{
// FUNCTION: 0x00429B20
void GameSummaryServiceRegistration::Initialize()
{
    ServiceHubImpl *hub = DAT_00C1D9E4;
    GameSummaryService *service = FUN_00427DB0(DAT_00C1D9E4);
    hub->services[10] = service;
}
} // namespace Fesl
