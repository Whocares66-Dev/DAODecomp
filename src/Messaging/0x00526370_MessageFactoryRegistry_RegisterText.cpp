#include "GUI/SetCursorMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x00526370
template<> void MessageFactoryRegistry::RegisterText<GUI::SetCursorMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, GUI::SetCursorMessage::CreateDefault, name);
}
