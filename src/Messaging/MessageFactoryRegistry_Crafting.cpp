#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "CountIngredientsMessage.h"
#include "CraftItemMessage.h"

// From src/Messaging/0x00727CA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00727CA0 MessageFactoryRegistry::RegisterText<CountIngredientsMessage>
template void MessageFactoryRegistry::RegisterText<CountIngredientsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00727D60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00727D60 MessageFactoryRegistry::RegisterText<CraftItemMessage>
template void MessageFactoryRegistry::RegisterText<CraftItemMessage>(const ECBase::ECString &name);
