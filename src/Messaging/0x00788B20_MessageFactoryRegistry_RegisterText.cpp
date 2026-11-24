#include "PauseMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00788B20 MessageFactoryRegistry::RegisterText<PauseMessage>
template void MessageFactoryRegistry::RegisterText<PauseMessage>(const ECBase::ECString& name);
