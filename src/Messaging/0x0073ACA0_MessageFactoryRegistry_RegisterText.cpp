#include "CharGenSelectNameMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0073ACA0 MessageFactoryRegistry::RegisterText<CharGenSelectNameMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectNameMessage>(const ECBase::ECString& name);
