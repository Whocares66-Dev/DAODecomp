#include "WorldMapClosedMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00701D30 MessageFactoryRegistry::RegisterText<WorldMapClosedMessage>
template void MessageFactoryRegistry::RegisterText<WorldMapClosedMessage>(const ECBase::ECString& name);
