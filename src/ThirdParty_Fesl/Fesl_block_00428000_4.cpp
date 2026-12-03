// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/TelemetryManagerImpl.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/TitleParametersImpl.h"
#include "ServiceHubImpl.h"
#include "DirtySDK/TelemApi.h"

namespace Fesl
{

// From src/ThirdParty_Fesl/0x00428A90_FUN_00428A90.cpp
// FUNCTION: 0x00428A90
TelemetryManagerImpl::TelemetryManagerImpl(::ServiceHubImpl *hub) : connectionState(1), lastError(0), state(0)
{
    int size =
        static_cast<const FrameworkParameters *>(DAT_00C1DA08->GetFrameworkParameters())->GetMaxTelemetryEvents();
    telemetry = DirtySDK::TelemApiCreate(size, 1);
    hub->AddListener(static_cast<FeslUnknown_0041D440 *>(this));
    DAT_00C1DA20->AddStateListener(static_cast<FeslUnknown_0041CC70 *>(this));
}

} // namespace Fesl
