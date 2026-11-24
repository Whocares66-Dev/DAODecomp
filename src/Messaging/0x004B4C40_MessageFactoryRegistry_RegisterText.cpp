#include "SetAddInSeenMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x004B4C40 MessageFactoryRegistry::RegisterText<SetAddInSeenMessage>
template void MessageFactoryRegistry::RegisterText<SetAddInSeenMessage>(const ECBase::ECString& name);
