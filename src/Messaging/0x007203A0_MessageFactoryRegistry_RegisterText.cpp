#include "ShowItemExamineMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x007203A0
template<> void MessageFactoryRegistry::RegisterText<ShowItemExamineMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, ShowItemExamineMessage::Create, name);
}
