#include "ToggleFullScreenGUIMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x00785520
template<> void Messages::BindingTextRegistry::RegisterBindingText<ToggleFullScreenGUIMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, ToggleFullScreenGUIMessage::Create, name);
}
