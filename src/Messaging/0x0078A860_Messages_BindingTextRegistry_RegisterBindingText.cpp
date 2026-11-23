#include "RimLoadedMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x0078A860
template<> void Messages::BindingTextRegistry::RegisterBindingText<RimLoadedMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, RimLoadedMessage::Create, name);
}
