#include "InstallContentMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x004B4880 MessageFactoryRegistry::RegisterText<InstallContentMessage>
template void MessageFactoryRegistry::RegisterText<InstallContentMessage>(const ECBase::ECString& name);
