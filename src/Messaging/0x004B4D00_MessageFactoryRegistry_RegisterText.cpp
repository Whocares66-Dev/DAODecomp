#include "UpdateGameMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x004B4D00 MessageFactoryRegistry::RegisterText<UpdateGameMessage>
template void MessageFactoryRegistry::RegisterText<UpdateGameMessage>(const ECBase::ECString& name);
