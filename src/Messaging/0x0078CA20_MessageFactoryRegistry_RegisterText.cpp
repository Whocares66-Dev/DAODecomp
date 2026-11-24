#include "UnselectPartyMemberMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078CA20 MessageFactoryRegistry::RegisterText<UnselectPartyMemberMessage>
template void MessageFactoryRegistry::RegisterText<UnselectPartyMemberMessage>(const ECBase::ECString& name);
