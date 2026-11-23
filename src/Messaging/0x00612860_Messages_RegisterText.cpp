#include "GUI/GoToGuiWithFollowerMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x00612860
template<> void MessageFactoryRegistry::RegisterText<GUI::GoToGuiWithFollowerMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, GUI::GoToGuiWithFollowerMessage::CreateDefault, name);
}
