#include "SaveGameMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007864E0 MessageFactoryRegistry::RegisterText<SaveGameMessage>
template void MessageFactoryRegistry::RegisterText<SaveGameMessage>(const ECBase::ECString& name);
