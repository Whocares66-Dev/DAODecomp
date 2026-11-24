#include "DropItemMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007895A0 MessageFactoryRegistry::RegisterText<DropItemMessage>
template void MessageFactoryRegistry::RegisterText<DropItemMessage>(const ECBase::ECString& name);
