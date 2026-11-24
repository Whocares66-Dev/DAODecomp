#include "GiftItemMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007802A0 MessageFactoryRegistry::RegisterText<GiftItemMessage>
template void MessageFactoryRegistry::RegisterText<GiftItemMessage>(const ECBase::ECString& name);
