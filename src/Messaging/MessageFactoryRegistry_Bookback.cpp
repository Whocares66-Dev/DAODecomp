#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "ShowBookContentsMessage.h"
#include "ShowBookFrontMessage.h"
#include "HideBookFrontMessage.h"
#include "HideBookBackMessage.h"

// From src/Messaging/0x007175B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007175B0 MessageFactoryRegistry::RegisterText<ShowBookContentsMessage>
template void MessageFactoryRegistry::RegisterText<ShowBookContentsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00717670_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00717670 MessageFactoryRegistry::RegisterText<ShowBookFrontMessage>
template void MessageFactoryRegistry::RegisterText<ShowBookFrontMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00717730_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00717730 MessageFactoryRegistry::RegisterText<HideBookFrontMessage>
template void MessageFactoryRegistry::RegisterText<HideBookFrontMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007177F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007177F0 MessageFactoryRegistry::RegisterText<HideBookBackMessage>
template void MessageFactoryRegistry::RegisterText<HideBookBackMessage>(const ECBase::ECString &name);
