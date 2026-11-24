#include "AcceptTOSMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0061E1B0 MessageFactoryRegistry::RegisterText<AcceptTOSMessage>
template void MessageFactoryRegistry::RegisterText<AcceptTOSMessage>(const ECBase::ECString& name);
