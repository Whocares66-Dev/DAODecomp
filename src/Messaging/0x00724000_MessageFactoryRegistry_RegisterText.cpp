#include "AddInDisableMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00724000 MessageFactoryRegistry::RegisterText<AddInDisableMessage>
template void MessageFactoryRegistry::RegisterText<AddInDisableMessage>(const ECBase::ECString& name);
