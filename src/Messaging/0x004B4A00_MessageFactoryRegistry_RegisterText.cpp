#include "RetryDownloadOrInstallMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x004B4A00 MessageFactoryRegistry::RegisterText<RetryDownloadOrInstallMessage>
template void MessageFactoryRegistry::RegisterText<RetryDownloadOrInstallMessage>(const ECBase::ECString& name);
