#include "ContainerChangedMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00732400 MessageFactoryRegistry::RegisterText<ContainerChangedMessage>
template void MessageFactoryRegistry::RegisterText<ContainerChangedMessage>(const ECBase::ECString& name);
