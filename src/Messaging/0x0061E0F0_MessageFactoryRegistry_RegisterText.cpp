#include "CancelTOSMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0061E0F0 MessageFactoryRegistry::RegisterText<CancelTOSMessage>
template void MessageFactoryRegistry::RegisterText<CancelTOSMessage>(const ECBase::ECString& name);
