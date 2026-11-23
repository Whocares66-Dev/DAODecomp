#include "GUIDialogResultMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x005DC200
template<> void MessageFactoryRegistry::RegisterText<GUIDialogResultMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, GUIDialogResultMessage::Create, name);
}
