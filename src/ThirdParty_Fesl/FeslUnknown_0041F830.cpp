// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_0041F830.h"
#include "Fesl/AchievementService.h"
#include "Fesl/FeslUnknown_0042F830.h"
#include "Fesl/FeslUnknown_0041CC30.h"
#include "Fesl/FeslUnknown_00431180.h"
#include <new>

extern Fesl::FeslUnknown_0042F830* DAT_00C1D9E4;

Fesl::FeslUnknown_0041CC30* FUN_004405D0(Fesl::FeslUnknown_0042F830* hub);

namespace Fesl {

// FUNCTION: 0x0041F830
void FeslUnknown_0041F830::Shutdown()
{
    FeslUnknown_0041CC30*& manager =
        reinterpret_cast<FeslUnknown_0041CC30*&>(DAT_00C1D9E4->managers[0]);
    if (manager)
        delete manager;
    manager = 0;
    FeslUnknown_00431180*& service =
        reinterpret_cast<FeslUnknown_00431180*&>(DAT_00C1D9E4->services[1]);
    if (service)
        delete service;
    service = 0;
}

// FUNCTION: 0x0041F880
const char* FeslUnknown_0041F830::Name()
{
    return "AchievementManager";
}

} // namespace Fesl

__forceinline Fesl::AchievementService::AchievementService(FeslUnknown_0042F830* hub)
    : FeslUnknown_00421660(hub)
{
    FUN_00421E40();
}

// Allocates and initializes the achievement service.
// FUNCTION: 0x00426140
Fesl::AchievementService* FUN_00426140(Fesl::FeslUnknown_0042F830* hub)
{
    void* memory;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::AchievementService), 0);
    else
        memory = malloc(sizeof(Fesl::AchievementService));
    if (memory)
        return new (memory) Fesl::AchievementService(hub);
    return 0;
}

namespace Fesl {

// FUNCTION: 0x00429B60
void FeslUnknown_0041F830::Initialize()
{
    FeslUnknown_0042F830* hub = DAT_00C1D9E4;
    AchievementService* service = FUN_00426140(DAT_00C1D9E4);
    hub->services[1] = service;

    hub = DAT_00C1D9E4;
    FeslUnknown_0041CC30* manager = FUN_004405D0(DAT_00C1D9E4);
    hub->managers[0] = manager;
}

} // namespace Fesl
