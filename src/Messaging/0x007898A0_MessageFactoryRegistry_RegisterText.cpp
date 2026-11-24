#include "UnequipItemMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007898A0 MessageFactoryRegistry::RegisterText<UnequipItemMessage>
template void MessageFactoryRegistry::RegisterText<UnequipItemMessage>(const ECBase::ECString& name);
