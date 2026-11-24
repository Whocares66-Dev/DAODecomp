#include "DeleteSelectedScreenshotsMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00626050 MessageFactoryRegistry::RegisterText<DeleteSelectedScreenshotsMessage>
template void MessageFactoryRegistry::RegisterText<DeleteSelectedScreenshotsMessage>(const ECBase::ECString& name);
