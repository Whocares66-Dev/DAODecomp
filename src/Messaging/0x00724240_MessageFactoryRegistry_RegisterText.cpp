#include "GoToRedeemCodeMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00724240 MessageFactoryRegistry::RegisterText<GoToRedeemCodeMessage>
template void MessageFactoryRegistry::RegisterText<GoToRedeemCodeMessage>(const ECBase::ECString& name);
