#include "ValidateActionMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007B0750 MessageFactoryRegistry::RegisterText<ValidateActionMessage>
template void MessageFactoryRegistry::RegisterText<ValidateActionMessage>(const ECBase::ECString& name);
