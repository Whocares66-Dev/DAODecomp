#include "PushGUIScreenMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x00785BE0
template<> void MessageFactoryRegistry::RegisterText<PushGUIScreenMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, PushGUIScreenMessage::Create, name);
}
