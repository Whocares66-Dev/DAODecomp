#include "ActivateAnalogTargetModeMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007846E0 MessageFactoryRegistry::RegisterText<ActivateAnalogTargetModeMessage>
template void MessageFactoryRegistry::RegisterText<ActivateAnalogTargetModeMessage>(const ECBase::ECString& name);
