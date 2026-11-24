#include "RightThumbstickMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078ADA0 MessageFactoryRegistry::RegisterText<RightThumbstickMessage>
template void MessageFactoryRegistry::RegisterText<RightThumbstickMessage>(const ECBase::ECString& name);
