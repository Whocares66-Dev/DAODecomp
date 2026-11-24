#include "PopGUIScreenMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00785D60 MessageFactoryRegistry::RegisterText<PopGUIScreenMessage>
template void MessageFactoryRegistry::RegisterText<PopGUIScreenMessage>(const ECBase::ECString& name);
