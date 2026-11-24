#include "RimLoadedMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078A7A0 MessageFactoryRegistry::RegisterText<RimLoadedMessage>
template void MessageFactoryRegistry::RegisterText<RimLoadedMessage>(const ECBase::ECString& name);
