#include "GUI/GoToCodexMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x00612560
template<> void MessageFactoryRegistry::RegisterText<GUI::GoToCodexMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, GUI::GoToCodexMessage::CreateDefault, name);
}
