#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "HideAlertMessage.h"
#include "HideUberAlertMessage.h"

// From src/Messaging/0x00639530_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00639530 MessageFactoryRegistry::RegisterText<HideAlertMessage>
template void MessageFactoryRegistry::RegisterText<HideAlertMessage>(const ECBase::ECString &name);

// From src/Messaging/0x006395F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x006395F0 MessageFactoryRegistry::RegisterText<HideUberAlertMessage>
template void MessageFactoryRegistry::RegisterText<HideUberAlertMessage>(const ECBase::ECString &name);
