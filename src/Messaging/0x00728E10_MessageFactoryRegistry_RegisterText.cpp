#include "FadeCompleteMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00728E10 MessageFactoryRegistry::RegisterText<FadeCompleteMessage>
template void MessageFactoryRegistry::RegisterText<FadeCompleteMessage>(const ECBase::ECString& name);
