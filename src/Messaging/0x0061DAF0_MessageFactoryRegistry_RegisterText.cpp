#include "DoCancelLoginMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0061DAF0 MessageFactoryRegistry::RegisterText<DoCancelLoginMessage>
template void MessageFactoryRegistry::RegisterText<DoCancelLoginMessage>(const ECBase::ECString& name);
