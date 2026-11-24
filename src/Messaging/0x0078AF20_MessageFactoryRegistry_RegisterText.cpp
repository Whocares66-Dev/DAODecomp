#include "TeleportPlayerMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078AF20 MessageFactoryRegistry::RegisterText<TeleportPlayerMessage>
template void MessageFactoryRegistry::RegisterText<TeleportPlayerMessage>(const ECBase::ECString& name);
