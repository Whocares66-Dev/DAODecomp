#include "SelectPartyMemberIndexMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00780D20 MessageFactoryRegistry::RegisterText<SelectPartyMemberIndexMessage>
template void MessageFactoryRegistry::RegisterText<SelectPartyMemberIndexMessage>(const ECBase::ECString& name);
