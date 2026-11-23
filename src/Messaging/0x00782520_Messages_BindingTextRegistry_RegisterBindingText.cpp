#include "MarkCodexAsReadMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x00782520
template<> void Messages::BindingTextRegistry::RegisterBindingText<MarkCodexAsReadMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, MarkCodexAsReadMessage::Create, name);
}
