// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/TelemetryManagerRegistration.h"
#include "ServiceHubImpl.h"
#include "Fesl/FeslUnknown_0041CC30.h"

namespace Fesl
{
// FUNCTION: 0x0041F890
void TelemetryManagerRegistration::Shutdown()
{
    FeslUnknown_0041CC30 *&manager = reinterpret_cast<FeslUnknown_0041CC30 *&>(DAT_00C1D9E4->managers[7]);
    if (manager)
        delete manager;
    manager = 0;
}

// FUNCTION: 0x0041F8C0
const char *TelemetryManagerRegistration::Name()
{
    return "TelemetryManager";
}
} // namespace Fesl
