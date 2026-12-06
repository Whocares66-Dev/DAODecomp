#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "CharGenStartMessage.h"
#include "ResetMessage.h"
#include "CharGenEndMessage.h"
#include "CharGenAssignAttributeMessage.h"
#include "CharGenAssignAbilityMessage.h"
#include "AutoLevelUpMessage.h"
#include "LoadSeededCharactersMessage.h"
#include "UpdatePaperDollFromSeededCharacterMessage.h"

// From src/Messaging/0x007FD330_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD330 MessageFactoryRegistry::RegisterText<CharGenStartMessage>
template void MessageFactoryRegistry::RegisterText<CharGenStartMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007FD3F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD3F0 MessageFactoryRegistry::RegisterText<ResetMessage>
template void MessageFactoryRegistry::RegisterText<ResetMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007FD4B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD4B0 MessageFactoryRegistry::RegisterText<CharGenEndMessage>
template void MessageFactoryRegistry::RegisterText<CharGenEndMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007FD570_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD570 MessageFactoryRegistry::RegisterText<CharGenAssignAttributeMessage>
template void MessageFactoryRegistry::RegisterText<CharGenAssignAttributeMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007FD630_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD630 MessageFactoryRegistry::RegisterText<CharGenAssignAbilityMessage>
template void MessageFactoryRegistry::RegisterText<CharGenAssignAbilityMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007FD6F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD6F0 MessageFactoryRegistry::RegisterText<AutoLevelUpMessage>
template void MessageFactoryRegistry::RegisterText<AutoLevelUpMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007FD7B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD7B0 MessageFactoryRegistry::RegisterText<LoadSeededCharactersMessage>
template void MessageFactoryRegistry::RegisterText<LoadSeededCharactersMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007FD870_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007FD870 MessageFactoryRegistry::RegisterText<UpdatePaperDollFromSeededCharacterMessage>
template void MessageFactoryRegistry::RegisterText<UpdatePaperDollFromSeededCharacterMessage>(
    const ECBase::ECString &name);
