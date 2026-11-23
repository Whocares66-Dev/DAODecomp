#include "GUI/RunScriptMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x005262B0
template<> void MessageFactoryRegistry::RegisterText<GUI::RunScriptMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, GUI::RunScriptMessage::CreateDefault, name);
}
