#include "GUI/HideConversationGUIMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00611EA0 MessageFactoryRegistry::RegisterText<GUI::HideConversationGUIMessage>
template void MessageFactoryRegistry::RegisterText<GUI::HideConversationGUIMessage>(const ECBase::ECString& name);
