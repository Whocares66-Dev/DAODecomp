#include "RetrieveScreenshotListMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00625E10 MessageFactoryRegistry::RegisterText<RetrieveScreenshotListMessage>
template void MessageFactoryRegistry::RegisterText<RetrieveScreenshotListMessage>(const ECBase::ECString& name);
