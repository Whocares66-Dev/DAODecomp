#include "ToggleFullScreenGUIMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x00785460
template<> void MessageFactoryRegistry::RegisterText<ToggleFullScreenGUIMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, ToggleFullScreenGUIMessage::Create, name);
}
