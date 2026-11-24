#include "DoLogoutMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0061DA30 MessageFactoryRegistry::RegisterText<DoLogoutMessage>
template void MessageFactoryRegistry::RegisterText<DoLogoutMessage>(const ECBase::ECString& name);
