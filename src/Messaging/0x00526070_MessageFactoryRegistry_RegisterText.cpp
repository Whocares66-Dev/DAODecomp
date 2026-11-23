#include "GUI/PrintToLogWindowMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x00526070
template<> void MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, GUI::PrintToLogWindowMessage::CreateDefault, name);
}
