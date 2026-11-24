#include "SwitchWeaponSetMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00789A20 MessageFactoryRegistry::RegisterText<SwitchWeaponSetMessage>
template void MessageFactoryRegistry::RegisterText<SwitchWeaponSetMessage>(const ECBase::ECString& name);
