#include "EnableKeyRemappingMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x0078C420
template<> void MessageFactoryRegistry::RegisterText<EnableKeyRemappingMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, EnableKeyRemappingMessage::Create, name);
}
