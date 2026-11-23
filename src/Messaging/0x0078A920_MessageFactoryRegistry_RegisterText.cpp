#include "RimUnloadedMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x0078A920
template<> void MessageFactoryRegistry::RegisterText<RimUnloadedMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, RimUnloadedMessage::Create, name);
}
