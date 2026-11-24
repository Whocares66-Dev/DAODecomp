#include "InventoryClosedMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007889A0 MessageFactoryRegistry::RegisterText<InventoryClosedMessage>
template void MessageFactoryRegistry::RegisterText<InventoryClosedMessage>(const ECBase::ECString& name);
