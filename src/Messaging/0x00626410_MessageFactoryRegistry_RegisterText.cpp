#include "LoadScreenshotInfoMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00626410 MessageFactoryRegistry::RegisterText<LoadScreenshotInfoMessage>
template void MessageFactoryRegistry::RegisterText<LoadScreenshotInfoMessage>(const ECBase::ECString& name);
