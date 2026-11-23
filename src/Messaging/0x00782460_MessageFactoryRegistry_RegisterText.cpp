#include "MarkCodexAsReadMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x00782460
template<> void MessageFactoryRegistry::RegisterText<MarkCodexAsReadMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, MarkCodexAsReadMessage::Create, name);
}
