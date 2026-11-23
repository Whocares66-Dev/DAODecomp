#include "SetQuickslotMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x007133D0
template<> void MessageFactoryRegistry::RegisterText<SetQuickslotMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, SetQuickslotMessage::Create, name);
}
