#include "CancelPurchaseMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00724DA0 MessageFactoryRegistry::RegisterText<CancelPurchaseMessage>
template void MessageFactoryRegistry::RegisterText<CancelPurchaseMessage>(const ECBase::ECString& name);
