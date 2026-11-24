#include "RawInputMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078C2A0 MessageFactoryRegistry::RegisterText<RawInputMessage>
template void MessageFactoryRegistry::RegisterText<RawInputMessage>(const ECBase::ECString& name);
