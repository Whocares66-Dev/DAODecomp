#include "SelectScreenshotMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00625ED0 MessageFactoryRegistry::RegisterText<SelectScreenshotMessage>
template void MessageFactoryRegistry::RegisterText<SelectScreenshotMessage>(const ECBase::ECString& name);
