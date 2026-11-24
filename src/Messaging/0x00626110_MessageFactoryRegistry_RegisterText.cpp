#include "UnselectAllScreenshotsMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00626110 MessageFactoryRegistry::RegisterText<UnselectAllScreenshotsMessage>
template void MessageFactoryRegistry::RegisterText<UnselectAllScreenshotsMessage>(const ECBase::ECString& name);
