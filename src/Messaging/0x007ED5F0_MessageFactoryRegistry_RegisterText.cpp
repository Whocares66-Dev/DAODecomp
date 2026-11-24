#include "SellItemMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007ED5F0 MessageFactoryRegistry::RegisterText<SellItemMessage>
template void MessageFactoryRegistry::RegisterText<SellItemMessage>(const ECBase::ECString& name);
