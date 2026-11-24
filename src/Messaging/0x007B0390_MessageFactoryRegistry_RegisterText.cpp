#include "DirtyPresetMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007B0390 MessageFactoryRegistry::RegisterText<DirtyPresetMessage>
template void MessageFactoryRegistry::RegisterText<DirtyPresetMessage>(const ECBase::ECString& name);
