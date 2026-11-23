#include "GUI/PrintToLogMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x00525FB0
template<> void MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, GUI::PrintToLogMessage::CreateDefault, name);
}
