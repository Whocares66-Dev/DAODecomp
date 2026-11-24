#include "HideAllFloatiesMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078A320 MessageFactoryRegistry::RegisterText<HideAllFloatiesMessage>
template void MessageFactoryRegistry::RegisterText<HideAllFloatiesMessage>(const ECBase::ECString& name);
