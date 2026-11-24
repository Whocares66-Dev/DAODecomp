#include "GUI/HideContainerGUIMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00612320 MessageFactoryRegistry::RegisterText<GUI::HideContainerGUIMessage>
template void MessageFactoryRegistry::RegisterText<GUI::HideContainerGUIMessage>(const ECBase::ECString& name);
