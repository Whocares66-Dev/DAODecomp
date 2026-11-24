#include "LeftThumbstickMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078AC20 MessageFactoryRegistry::RegisterText<LeftThumbstickMessage>
template void MessageFactoryRegistry::RegisterText<LeftThumbstickMessage>(const ECBase::ECString& name);
