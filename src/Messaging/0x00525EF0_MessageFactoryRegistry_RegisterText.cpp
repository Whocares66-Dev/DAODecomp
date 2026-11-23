#include "GUI/PrintToConsoleMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x00525EF0
template<> void MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, GUI::PrintToConsoleMessage::Create, name);
}
