#include "GUI/ShowJournalGUIMessage.h"
#include "MessageRegistry.h"
#include "StdWString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00611C60 MessageFactoryRegistry::RegisterText<GUI::ShowJournalGUIMessage>
template void MessageFactoryRegistry::RegisterText<GUI::ShowJournalGUIMessage>(const ECBase::ECString& name);
