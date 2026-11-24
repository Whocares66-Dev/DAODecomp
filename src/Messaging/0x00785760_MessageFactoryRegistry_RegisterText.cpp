#include "HideFullScreenGUIMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00785760 MessageFactoryRegistry::RegisterText<HideFullScreenGUIMessage>
template void MessageFactoryRegistry::RegisterText<HideFullScreenGUIMessage>(const ECBase::ECString& name);
