#include "GUI/HideInventoryGUIMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00611BA0 MessageFactoryRegistry::RegisterText<GUI::HideInventoryGUIMessage>
template void MessageFactoryRegistry::RegisterText<GUI::HideInventoryGUIMessage>(const ECBase::ECString& name);
