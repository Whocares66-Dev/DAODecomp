#include "PushGUIScreenMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x00785CA0
template<> void Messages::BindingTextRegistry::RegisterBindingText<PushGUIScreenMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, PushGUIScreenMessage::Create, name);
}
