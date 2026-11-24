#include "GUI/ShowContainerGUIMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00612260 MessageFactoryRegistry::RegisterText<GUI::ShowContainerGUIMessage>
template void MessageFactoryRegistry::RegisterText<GUI::ShowContainerGUIMessage>(const ECBase::ECString& name);
