#include "ExitToStartMenuMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078B220 MessageFactoryRegistry::RegisterText<ExitToStartMenuMessage>
template void MessageFactoryRegistry::RegisterText<ExitToStartMenuMessage>(const ECBase::ECString& name);
