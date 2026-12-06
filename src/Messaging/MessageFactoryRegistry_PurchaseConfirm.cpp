#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "ConfirmPurchaseMessage.h"
#include "CancelPurchaseMessage.h"

// From src/Messaging/0x00724CE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724CE0 MessageFactoryRegistry::RegisterText<ConfirmPurchaseMessage>
template void MessageFactoryRegistry::RegisterText<ConfirmPurchaseMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00724DA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724DA0 MessageFactoryRegistry::RegisterText<CancelPurchaseMessage>
template void MessageFactoryRegistry::RegisterText<CancelPurchaseMessage>(const ECBase::ECString &name);
