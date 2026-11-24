#include "CancelAccountCreationMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0061DF70 MessageFactoryRegistry::RegisterText<CancelAccountCreationMessage>
template void MessageFactoryRegistry::RegisterText<CancelAccountCreationMessage>(const ECBase::ECString& name);
