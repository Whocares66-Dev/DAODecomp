#include "SetSaveLoadModeMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00786360 MessageFactoryRegistry::RegisterText<SetSaveLoadModeMessage>
template void MessageFactoryRegistry::RegisterText<SetSaveLoadModeMessage>(const ECBase::ECString& name);
