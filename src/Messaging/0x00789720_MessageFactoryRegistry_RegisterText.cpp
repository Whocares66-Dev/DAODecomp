#include "EquipItemMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00789720 MessageFactoryRegistry::RegisterText<EquipItemMessage>
template void MessageFactoryRegistry::RegisterText<EquipItemMessage>(const ECBase::ECString& name);
