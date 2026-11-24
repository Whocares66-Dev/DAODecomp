#include "LoadExternalSaveMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00786960 MessageFactoryRegistry::RegisterText<LoadExternalSaveMessage>
template void MessageFactoryRegistry::RegisterText<LoadExternalSaveMessage>(const ECBase::ECString& name);
