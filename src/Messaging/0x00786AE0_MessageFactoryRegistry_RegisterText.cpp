#include "DeleteSaveGameMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00786AE0 MessageFactoryRegistry::RegisterText<DeleteSaveGameMessage>
template void MessageFactoryRegistry::RegisterText<DeleteSaveGameMessage>(const ECBase::ECString& name);
