#include "SelectNextCharacterMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00780A20 MessageFactoryRegistry::RegisterText<SelectNextCharacterMessage>
template void MessageFactoryRegistry::RegisterText<SelectNextCharacterMessage>(const ECBase::ECString& name);
