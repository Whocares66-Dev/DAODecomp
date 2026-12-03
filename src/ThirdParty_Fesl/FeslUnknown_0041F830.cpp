// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AchievementManagerRegistration.h"
#include "Fesl/AchievementService.h"
#include "ServiceHubImpl.h"
#include "Fesl/FeslUnknown_0041CC30.h"
#include "Fesl/TxnService.h"
#include <new>

namespace Fesl
{
class AchievementManagerImpl;
}
Fesl::AchievementManagerImpl *FUN_004405D0(int hub);

namespace Fesl
{

// FUNCTION: 0x0041F830
void AchievementManagerRegistration::Shutdown()
{
    ManagerBase *&manager = reinterpret_cast<ManagerBase *&>(DAT_00C1D9E4->managers[0]);
    if (manager)
        delete manager;
    manager = 0;
    TxnService *&service = reinterpret_cast<TxnService *&>(DAT_00C1D9E4->services[1]);
    if (service)
        delete service;
    service = 0;
}

// FUNCTION: 0x0041F880
const char *AchievementManagerRegistration::Name()
{
    return "AchievementManager";
}

} // namespace Fesl

__forceinline Fesl::AchievementService::AchievementService(ServiceHubImpl *hub) : HubService(hub)
{
    FUN_00421E40();
}

// Allocates and initializes the achievement service.
// FUNCTION: 0x00426140
Fesl::AchievementService *FUN_00426140(ServiceHubImpl *hub)
{
    void *memory;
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

namespace Fesl
{

// FUNCTION: 0x00429B60
void AchievementManagerRegistration::Initialize()
{
    ServiceHubImpl *hub = DAT_00C1D9E4;
    AchievementService *service = FUN_00426140(DAT_00C1D9E4);
    hub->services[1] = service;

    hub = DAT_00C1D9E4;
    AchievementManagerImpl *manager = FUN_004405D0(reinterpret_cast<int>(DAT_00C1D9E4));
    hub->managers[0] = manager;
}

} // namespace Fesl
