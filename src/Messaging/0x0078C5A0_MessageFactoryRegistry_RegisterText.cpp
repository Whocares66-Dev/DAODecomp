#include "DisableKeyRemappingMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078C5A0 MessageFactoryRegistry::RegisterText<DisableKeyRemappingMessage>
template void MessageFactoryRegistry::RegisterText<DisableKeyRemappingMessage>(const ECBase::ECString& name);
