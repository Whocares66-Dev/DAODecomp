#include "SetFullScreenGUIMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007852E0 MessageFactoryRegistry::RegisterText<SetFullScreenGUIMessage>
template void MessageFactoryRegistry::RegisterText<SetFullScreenGUIMessage>(const ECBase::ECString& name);
