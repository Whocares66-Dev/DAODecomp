#include "AcquireAllItemsMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00789420 MessageFactoryRegistry::RegisterText<AcquireAllItemsMessage>
template void MessageFactoryRegistry::RegisterText<AcquireAllItemsMessage>(const ECBase::ECString& name);
