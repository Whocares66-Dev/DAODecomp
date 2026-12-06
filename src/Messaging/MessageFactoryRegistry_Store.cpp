#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "BuyItemMessage.h"
#include "SellItemMessage.h"
#include "CloseStoreMessage.h"

// From src/Messaging/0x007ED530_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007ED530 MessageFactoryRegistry::RegisterText<BuyItemMessage>
template void MessageFactoryRegistry::RegisterText<BuyItemMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007ED5F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007ED5F0 MessageFactoryRegistry::RegisterText<SellItemMessage>
template void MessageFactoryRegistry::RegisterText<SellItemMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007ED6B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007ED6B0 MessageFactoryRegistry::RegisterText<CloseStoreMessage>
template void MessageFactoryRegistry::RegisterText<CloseStoreMessage>(const ECBase::ECString &name);
