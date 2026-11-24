#include "TakeScreenshotMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078BCA0 MessageFactoryRegistry::RegisterText<TakeScreenshotMessage>
template void MessageFactoryRegistry::RegisterText<TakeScreenshotMessage>(const ECBase::ECString& name);
