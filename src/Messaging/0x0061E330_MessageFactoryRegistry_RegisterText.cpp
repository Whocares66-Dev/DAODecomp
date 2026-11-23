#include "SetForwardingIdMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x0061E330
template<> void MessageFactoryRegistry::RegisterText<SetForwardingIdMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, SetForwardingIdMessage::Create, name);
}
