#include "GUI/RunConsoleCommandMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x00526130
template<> void MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, GUI::RunConsoleCommandMessage::CreateDefault, name);
}
