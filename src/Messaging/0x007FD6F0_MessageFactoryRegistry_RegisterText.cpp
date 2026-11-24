#include "AutoLevelUpMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007FD6F0 MessageFactoryRegistry::RegisterText<AutoLevelUpMessage>
template void MessageFactoryRegistry::RegisterText<AutoLevelUpMessage>(const ECBase::ECString& name);
