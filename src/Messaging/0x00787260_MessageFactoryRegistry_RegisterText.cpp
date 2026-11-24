#include "DeleteHeroMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00787260 MessageFactoryRegistry::RegisterText<DeleteHeroMessage>
template void MessageFactoryRegistry::RegisterText<DeleteHeroMessage>(const ECBase::ECString& name);
