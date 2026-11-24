#include "LoadModuleSkipUnauthorizedMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x005DC2C0 MessageFactoryRegistry::RegisterText<LoadModuleSkipUnauthorizedMessage>
template void MessageFactoryRegistry::RegisterText<LoadModuleSkipUnauthorizedMessage>(const ECBase::ECString& name);
