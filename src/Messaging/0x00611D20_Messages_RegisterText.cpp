#include "GUI/HideJournalGUIMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00611D20 MessageFactoryRegistry::RegisterText<GUI::HideJournalGUIMessage>
template void MessageFactoryRegistry::RegisterText<GUI::HideJournalGUIMessage>(const ECBase::ECString& name);
