#include "ShutDownToStartMenuMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078AAA0 MessageFactoryRegistry::RegisterText<ShutDownToStartMenuMessage>
template void MessageFactoryRegistry::RegisterText<ShutDownToStartMenuMessage>(const ECBase::ECString& name);
