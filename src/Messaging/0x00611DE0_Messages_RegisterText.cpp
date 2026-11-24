#include "GUI/ShowConversationGUIMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00611DE0 MessageFactoryRegistry::RegisterText<GUI::ShowConversationGUIMessage>
template void MessageFactoryRegistry::RegisterText<GUI::ShowConversationGUIMessage>(const ECBase::ECString& name);
