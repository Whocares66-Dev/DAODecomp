#include "AcquireItemMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007892A0 MessageFactoryRegistry::RegisterText<AcquireItemMessage>
template void MessageFactoryRegistry::RegisterText<AcquireItemMessage>(const ECBase::ECString& name);
