#include "HideGUIScreenMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00785A60 MessageFactoryRegistry::RegisterText<HideGUIScreenMessage>
template void MessageFactoryRegistry::RegisterText<HideGUIScreenMessage>(const ECBase::ECString& name);
