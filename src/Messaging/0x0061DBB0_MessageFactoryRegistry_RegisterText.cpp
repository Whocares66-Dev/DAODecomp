#include "ErrorResultMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0061DBB0 MessageFactoryRegistry::RegisterText<ErrorResultMessage>
template void MessageFactoryRegistry::RegisterText<ErrorResultMessage>(const ECBase::ECString& name);
