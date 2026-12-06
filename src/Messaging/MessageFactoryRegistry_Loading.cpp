#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "FadeCompleteMessage.h"

// From src/Messaging/0x00728E10_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00728E10 MessageFactoryRegistry::RegisterText<FadeCompleteMessage>
template void MessageFactoryRegistry::RegisterText<FadeCompleteMessage>(const ECBase::ECString &name);
