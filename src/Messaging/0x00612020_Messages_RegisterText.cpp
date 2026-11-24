#include "GUI/HideCharGenGUIMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00612020 MessageFactoryRegistry::RegisterText<GUI::HideCharGenGUIMessage>
template void MessageFactoryRegistry::RegisterText<GUI::HideCharGenGUIMessage>(const ECBase::ECString& name);
