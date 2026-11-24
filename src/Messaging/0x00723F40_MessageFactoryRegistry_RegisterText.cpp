#include "AddInEnableMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00723F40 MessageFactoryRegistry::RegisterText<AddInEnableMessage>
template void MessageFactoryRegistry::RegisterText<AddInEnableMessage>(const ECBase::ECString& name);
