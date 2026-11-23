#include "GUI/GoToJournalPRCTabMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x00612620
template<> void MessageFactoryRegistry::RegisterText<GUI::GoToJournalPRCTabMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, GUI::GoToJournalPRCTabMessage::CreateDefault, name);
}
