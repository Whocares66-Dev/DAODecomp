#include "TakeScreenshotMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x0078BD60
template<> void Messages::BindingTextRegistry::RegisterBindingText<TakeScreenshotMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, TakeScreenshotMessage::Create, name);
}
