#include "EnableKeyRemappingMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x0078C4E0
template<> void Messages::BindingTextRegistry::RegisterBindingText<EnableKeyRemappingMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, EnableKeyRemappingMessage::Create, name);
}
