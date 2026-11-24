#include "ConfirmPurchaseMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00724CE0 MessageFactoryRegistry::RegisterText<ConfirmPurchaseMessage>
template void MessageFactoryRegistry::RegisterText<ConfirmPurchaseMessage>(const ECBase::ECString& name);
