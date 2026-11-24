#include "BuyItemMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007ED530 MessageFactoryRegistry::RegisterText<BuyItemMessage>
template void MessageFactoryRegistry::RegisterText<BuyItemMessage>(const ECBase::ECString& name);
