#include "RestoreDefaultsMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078B820 MessageFactoryRegistry::RegisterText<RestoreDefaultsMessage>
template void MessageFactoryRegistry::RegisterText<RestoreDefaultsMessage>(const ECBase::ECString& name);
