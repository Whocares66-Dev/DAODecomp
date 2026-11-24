#include "ScreenshotInfoChangedMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x006261D0 MessageFactoryRegistry::RegisterText<ScreenshotInfoChangedMessage>
template void MessageFactoryRegistry::RegisterText<ScreenshotInfoChangedMessage>(const ECBase::ECString& name);
