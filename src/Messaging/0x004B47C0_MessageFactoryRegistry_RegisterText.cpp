#include "BuyDownloadMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x004B47C0 MessageFactoryRegistry::RegisterText<BuyDownloadMessage>
template void MessageFactoryRegistry::RegisterText<BuyDownloadMessage>(const ECBase::ECString& name);
