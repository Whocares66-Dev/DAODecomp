#include "ClearNewlyAcquiredFlagMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00732640 MessageFactoryRegistry::RegisterText<ClearNewlyAcquiredFlagMessage>
template void MessageFactoryRegistry::RegisterText<ClearNewlyAcquiredFlagMessage>(const ECBase::ECString& name);
