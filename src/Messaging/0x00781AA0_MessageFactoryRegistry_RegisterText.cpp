#include "SetGameModeMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00781AA0 MessageFactoryRegistry::RegisterText<SetGameModeMessage>
template void MessageFactoryRegistry::RegisterText<SetGameModeMessage>(const ECBase::ECString& name);
