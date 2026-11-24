#include "ReConnectMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00489290 MessageFactoryRegistry::RegisterText<ReConnectMessage>
template void MessageFactoryRegistry::RegisterText<ReConnectMessage>(const ECBase::ECString& name);
