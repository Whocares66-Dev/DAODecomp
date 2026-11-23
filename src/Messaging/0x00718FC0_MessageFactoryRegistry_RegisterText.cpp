#include "AreaTransitionMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x00718FC0
template<> void MessageFactoryRegistry::RegisterText<AreaTransitionMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, AreaTransitionMessage::Create, name);
}
