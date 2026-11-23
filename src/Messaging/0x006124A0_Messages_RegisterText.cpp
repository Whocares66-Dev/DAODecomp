#include "GUI/GoToQuestMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x006124A0
template<> void MessageFactoryRegistry::RegisterText<GUI::GoToQuestMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, GUI::GoToQuestMessage::CreateDefault, name);
}
