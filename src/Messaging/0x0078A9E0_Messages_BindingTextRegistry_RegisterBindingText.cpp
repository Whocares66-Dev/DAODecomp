#include "RimUnloadedMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x0078A9E0
template<> void Messages::BindingTextRegistry::RegisterBindingText<RimUnloadedMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, RimUnloadedMessage::Create, name);
}
