#include "LoadGameMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00786660 MessageFactoryRegistry::RegisterText<LoadGameMessage>
template void MessageFactoryRegistry::RegisterText<LoadGameMessage>(const ECBase::ECString& name);
