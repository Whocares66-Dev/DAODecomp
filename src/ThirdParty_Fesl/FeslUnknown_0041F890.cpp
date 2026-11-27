#include "Fesl/FeslUnknown_0041F890.h"
#include "Fesl/FeslUnknown_0042F830.h"
#include "Fesl/FeslUnknown_0041CC30.h"

extern Fesl::FeslUnknown_0042F830* DAT_00C1D9E4;

namespace Fesl {

// FUNCTION: 0x0041F890
void FeslUnknown_0041F890::Shutdown()
{
    FeslUnknown_0041CC30*& manager =
        reinterpret_cast<FeslUnknown_0041CC30*&>(DAT_00C1D9E4->managers[7]);
    if (manager)
        delete manager;
    manager = 0;
}

// FUNCTION: 0x0041F8C0
const char* FeslUnknown_0041F890::Name()
{
    return "TelemetryManager";
}

} // namespace Fesl
