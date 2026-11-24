#include "SetOfferSeenMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x004B4B80 MessageFactoryRegistry::RegisterText<SetOfferSeenMessage>
template void MessageFactoryRegistry::RegisterText<SetOfferSeenMessage>(const ECBase::ECString& name);
