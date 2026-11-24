#include "PerformAbilityMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00780120 MessageFactoryRegistry::RegisterText<PerformAbilityMessage>
template void MessageFactoryRegistry::RegisterText<PerformAbilityMessage>(const ECBase::ECString& name);
