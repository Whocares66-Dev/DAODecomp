#include "TakeScreenshotMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x0078BCA0
template<> void MessageFactoryRegistry::RegisterText<TakeScreenshotMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, TakeScreenshotMessage::Create, name);
}
