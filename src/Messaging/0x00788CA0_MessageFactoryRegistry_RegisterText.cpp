#include "UnpauseMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00788CA0 MessageFactoryRegistry::RegisterText<UnpauseMessage>
template void MessageFactoryRegistry::RegisterText<UnpauseMessage>(const ECBase::ECString& name);
