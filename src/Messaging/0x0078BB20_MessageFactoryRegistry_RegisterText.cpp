#include "PrevPageMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078BB20 MessageFactoryRegistry::RegisterText<PrevPageMessage>
template void MessageFactoryRegistry::RegisterText<PrevPageMessage>(const ECBase::ECString& name);
