#include "Fesl/FeslUnknown_0041F7F0.h"
#include "ServiceHubImpl.h"
#include "Fesl/FeslUnknown_00431180.h"

Fesl::FeslUnknown_00431180 *FUN_00428870(ServiceHubImpl *hub);

namespace Fesl
{

// FUNCTION: 0x0041F7F0
void FeslUnknown_0041F7F0::Shutdown()
{
    FeslUnknown_00431180 *&service = reinterpret_cast<FeslUnknown_00431180 *&>(DAT_00C1D9E4->services[16]);
    delete service;
    service = 0;
}

// FUNCTION: 0x0041F820
const char *FeslUnknown_0041F7F0::Name()
{
    return "RankingService";
}

// FUNCTION: 0x00429B40
void FeslUnknown_0041F7F0::Initialize()
{
    ServiceHubImpl *hub = DAT_00C1D9E4;
    FeslUnknown_00431180 *service = FUN_00428870(DAT_00C1D9E4);
    hub->services[16] = service;
}

} // namespace Fesl
