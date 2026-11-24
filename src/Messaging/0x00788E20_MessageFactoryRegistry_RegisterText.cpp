#include "UserTogglePauseMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00788E20 MessageFactoryRegistry::RegisterText<UserTogglePauseMessage>
template void MessageFactoryRegistry::RegisterText<UserTogglePauseMessage>(const ECBase::ECString& name);
