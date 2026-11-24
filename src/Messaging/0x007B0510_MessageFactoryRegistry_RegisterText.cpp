#include "SavePresetMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007B0510 MessageFactoryRegistry::RegisterText<SavePresetMessage>
template void MessageFactoryRegistry::RegisterText<SavePresetMessage>(const ECBase::ECString& name);
