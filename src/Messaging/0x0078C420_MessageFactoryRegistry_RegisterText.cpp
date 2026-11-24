#include "EnableKeyRemappingMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078C420 MessageFactoryRegistry::RegisterText<EnableKeyRemappingMessage>
template void MessageFactoryRegistry::RegisterText<EnableKeyRemappingMessage>(const ECBase::ECString& name);
