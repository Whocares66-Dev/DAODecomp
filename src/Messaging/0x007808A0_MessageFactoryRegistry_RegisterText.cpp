#include "SelectCharacterMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007808A0 MessageFactoryRegistry::RegisterText<SelectCharacterMessage>
template void MessageFactoryRegistry::RegisterText<SelectCharacterMessage>(const ECBase::ECString& name);
