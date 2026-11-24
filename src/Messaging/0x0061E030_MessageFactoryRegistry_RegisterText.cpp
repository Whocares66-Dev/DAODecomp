#include "ViewTOSMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0061E030 MessageFactoryRegistry::RegisterText<ViewTOSMessage>
template void MessageFactoryRegistry::RegisterText<ViewTOSMessage>(const ECBase::ECString& name);
