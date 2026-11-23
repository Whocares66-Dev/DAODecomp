#include "AddInStatusMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x00724180
template<> void MessageFactoryRegistry::RegisterText<AddInStatusMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, AddInStatusMessage::Create, name);
}
