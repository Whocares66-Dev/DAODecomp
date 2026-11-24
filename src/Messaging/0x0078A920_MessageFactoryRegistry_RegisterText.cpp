#include "RimUnloadedMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078A920 MessageFactoryRegistry::RegisterText<RimUnloadedMessage>
template void MessageFactoryRegistry::RegisterText<RimUnloadedMessage>(const ECBase::ECString& name);
