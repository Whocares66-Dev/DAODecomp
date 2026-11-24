#include "SelectResponseMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00780720 MessageFactoryRegistry::RegisterText<SelectResponseMessage>
template void MessageFactoryRegistry::RegisterText<SelectResponseMessage>(const ECBase::ECString& name);
