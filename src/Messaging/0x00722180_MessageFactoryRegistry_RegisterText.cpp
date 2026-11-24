#include "DeleteScreenshotsMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00722180 MessageFactoryRegistry::RegisterText<DeleteScreenshotsMessage>
template void MessageFactoryRegistry::RegisterText<DeleteScreenshotsMessage>(const ECBase::ECString& name);
