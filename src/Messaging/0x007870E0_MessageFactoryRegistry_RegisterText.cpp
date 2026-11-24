#include "SelectHeroMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007870E0 MessageFactoryRegistry::RegisterText<SelectHeroMessage>
template void MessageFactoryRegistry::RegisterText<SelectHeroMessage>(const ECBase::ECString& name);
