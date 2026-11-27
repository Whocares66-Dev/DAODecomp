#include "Fesl/FeslUnknown_0041F830.h"
#include "Fesl/FeslUnknown_0042F830.h"
#include "Fesl/FeslUnknown_0041CC30.h"
#include "Fesl/FeslUnknown_00431180.h"

extern Fesl::FeslUnknown_0042F830* DAT_00C1D9E4;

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
