#include "ResetMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007FD3F0 MessageFactoryRegistry::RegisterText<ResetMessage>
template void MessageFactoryRegistry::RegisterText<ResetMessage>(const ECBase::ECString& name);
