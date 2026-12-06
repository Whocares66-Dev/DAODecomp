#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "CharGenSelectLevelupClassMessage.h"

// From src/Messaging/0x00734170_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00734170 MessageFactoryRegistry::RegisterText<CharGenSelectLevelupClassMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectLevelupClassMessage>(const ECBase::ECString &name);
