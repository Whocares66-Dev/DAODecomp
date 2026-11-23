#include "ErrorResultMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x0061DBB0
template<> void MessageFactoryRegistry::RegisterText<ErrorResultMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, ErrorResultMessage::Create, name);
}
