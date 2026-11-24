#include "SetForwardingIdMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0061E330 MessageFactoryRegistry::RegisterText<SetForwardingIdMessage>
template void MessageFactoryRegistry::RegisterText<SetForwardingIdMessage>(const ECBase::ECString& name);
