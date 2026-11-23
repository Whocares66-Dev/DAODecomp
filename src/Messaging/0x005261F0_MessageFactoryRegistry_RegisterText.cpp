#include "GUI/RunClientScriptMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x005261F0
template<> void MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, GUI::RunClientScriptMessage::CreateDefault, name);
}
