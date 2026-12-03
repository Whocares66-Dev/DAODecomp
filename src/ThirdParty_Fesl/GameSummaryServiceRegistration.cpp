// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/GameSummaryServiceRegistration.h"
#include "ServiceHubImpl.h"
#include "Fesl/TxnService.h"

namespace Fesl
{
class GameSummaryService;
}
Fesl::GameSummaryService *FUN_00427DB0(ServiceHubImpl *hub);

namespace Fesl
{
// FUNCTION: 0x0041F7B0
void GameSummaryServiceRegistration::Shutdown()
{
    TxnService *&service = reinterpret_cast<TxnService *&>(DAT_00C1D9E4->services[10]);
    delete service;
    service = 0;
}

// FUNCTION: 0x0041F7E0
const char *GameSummaryServiceRegistration::Name()
{
    return "GameSummaryService";
}

// FUNCTION: 0x00429B20
void GameSummaryServiceRegistration::Initialize()
{
    ServiceHubImpl *hub = DAT_00C1D9E4;
    GameSummaryService *service = FUN_00427DB0(DAT_00C1D9E4);
    hub->services[10] = service;
}
} // namespace Fesl
