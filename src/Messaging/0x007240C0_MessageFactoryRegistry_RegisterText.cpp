#include "AddInDetailsMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x007240C0
template<> void MessageFactoryRegistry::RegisterText<AddInDetailsMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, AddInDetailsMessage::Create, name);
}
