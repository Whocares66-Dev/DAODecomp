#include "Fesl/FeslUnknown_0041F7B0.h"
#include "Fesl/FeslUnknown_0042F830.h"
#include "Fesl/FeslUnknown_00431180.h"

extern Fesl::FeslUnknown_0042F830* DAT_00C1D9E4;
Fesl::FeslUnknown_00431180* FUN_00427DB0(Fesl::FeslUnknown_0042F830* hub);

namespace Fesl {

// FUNCTION: 0x0041F7B0
void FeslUnknown_0041F7B0::Shutdown()
{
    FeslUnknown_00431180*& service =
        reinterpret_cast<FeslUnknown_00431180*&>(DAT_00C1D9E4->services[10]);
    delete service;
    service = 0;
}

// FUNCTION: 0x0041F7E0
const char* FeslUnknown_0041F7B0::Name()
{
    return "GameSummaryService";
}

// FUNCTION: 0x00429B20
void FeslUnknown_0041F7B0::Initialize()
{
    FeslUnknown_0042F830* hub = DAT_00C1D9E4;
    FeslUnknown_00431180* service = FUN_00427DB0(DAT_00C1D9E4);
    hub->services[10] = service;
}

} // namespace Fesl
