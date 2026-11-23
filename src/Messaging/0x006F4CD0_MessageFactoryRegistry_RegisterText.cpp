#include "SetActiveQuestMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x006F4CD0
template<> void MessageFactoryRegistry::RegisterText<SetActiveQuestMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, SetActiveQuestMessage::Create, name);
}
