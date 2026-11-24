#include "GUI/ShowCharGenGUIMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00611F60 MessageFactoryRegistry::RegisterText<GUI::ShowCharGenGUIMessage>
template void MessageFactoryRegistry::RegisterText<GUI::ShowCharGenGUIMessage>(const ECBase::ECString& name);
