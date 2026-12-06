#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "AddInEnableMessage.h"
#include "AddInDisableMessage.h"
#include "AddInDetailsMessage.h"
#include "AddInStatusMessage.h"
#include "GoToRedeemCodeMessage.h"
#include "GUIPRCDialogResultMessage.h"

// From src/Messaging/0x00723F40_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00723F40 MessageFactoryRegistry::RegisterText<AddInEnableMessage>
template void MessageFactoryRegistry::RegisterText<AddInEnableMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00724000_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724000 MessageFactoryRegistry::RegisterText<AddInDisableMessage>
template void MessageFactoryRegistry::RegisterText<AddInDisableMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007240C0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007240C0 MessageFactoryRegistry::RegisterText<AddInDetailsMessage>
template void MessageFactoryRegistry::RegisterText<AddInDetailsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00724180_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724180 MessageFactoryRegistry::RegisterText<AddInStatusMessage>
template void MessageFactoryRegistry::RegisterText<AddInStatusMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00724240_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724240 MessageFactoryRegistry::RegisterText<GoToRedeemCodeMessage>
template void MessageFactoryRegistry::RegisterText<GoToRedeemCodeMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00724300_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00724300 MessageFactoryRegistry::RegisterText<GUIPRCDialogResultMessage>
template void MessageFactoryRegistry::RegisterText<GUIPRCDialogResultMessage>(const ECBase::ECString &name);
