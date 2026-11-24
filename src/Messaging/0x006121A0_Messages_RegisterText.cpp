#include "HideCraftingGUIMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x006121A0 MessageFactoryRegistry::RegisterText<HideCraftingGUIMessage>
template void MessageFactoryRegistry::RegisterText<HideCraftingGUIMessage>(const ECBase::ECString& name);
