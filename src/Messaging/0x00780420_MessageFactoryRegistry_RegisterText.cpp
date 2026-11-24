#include "RequestTargetMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00780420 MessageFactoryRegistry::RegisterText<RequestTargetMessage>
template void MessageFactoryRegistry::RegisterText<RequestTargetMessage>(const ECBase::ECString& name);
