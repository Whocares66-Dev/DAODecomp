#include "OpenConsoleMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078D020 MessageFactoryRegistry::RegisterText<OpenConsoleMessage>
template void MessageFactoryRegistry::RegisterText<OpenConsoleMessage>(const ECBase::ECString& name);
