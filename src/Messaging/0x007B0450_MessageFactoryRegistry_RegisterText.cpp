#include "LoadPresetMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007B0450 MessageFactoryRegistry::RegisterText<LoadPresetMessage>
template void MessageFactoryRegistry::RegisterText<LoadPresetMessage>(const ECBase::ECString& name);
