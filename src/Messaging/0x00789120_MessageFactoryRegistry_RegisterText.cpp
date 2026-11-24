#include "ShowCreditsMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00789120 MessageFactoryRegistry::RegisterText<ShowCreditsMessage>
template void MessageFactoryRegistry::RegisterText<ShowCreditsMessage>(const ECBase::ECString& name);
