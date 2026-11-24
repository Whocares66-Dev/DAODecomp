#include "ToggleHoldPartyMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00781020 MessageFactoryRegistry::RegisterText<ToggleHoldPartyMessage>
template void MessageFactoryRegistry::RegisterText<ToggleHoldPartyMessage>(const ECBase::ECString& name);
