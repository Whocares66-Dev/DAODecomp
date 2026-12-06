#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "CharGenResetCreatureMessage.h"
#include "CharGenSelectGenderMessage.h"
#include "CharGenSelectRaceMessage.h"
#include "CharGenSelectClassMessage.h"
#include "CharGenSelectSpecializationMessage.h"
#include "CharGenSelectBackgroundMessage.h"
#include "CharGenStartAppearanceSceneMessage.h"
#include "CharGenSelectAppearanceAndSoundSetMessage.h"
#include "CharGenSelectNameMessage.h"
#include "CharGenUpdateBeardMessage.h"
#include "CharGenUploadInfoMessage.h"
#include "CharGenSaveInfoMessage.h"

// From src/Messaging/0x0073A6A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073A6A0 MessageFactoryRegistry::RegisterText<CharGenResetCreatureMessage>
template void MessageFactoryRegistry::RegisterText<CharGenResetCreatureMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073A760_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073A760 MessageFactoryRegistry::RegisterText<CharGenSelectGenderMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectGenderMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073A820_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073A820 MessageFactoryRegistry::RegisterText<CharGenSelectRaceMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectRaceMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073A8E0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073A8E0 MessageFactoryRegistry::RegisterText<CharGenSelectClassMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectClassMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073A9A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073A9A0 MessageFactoryRegistry::RegisterText<CharGenSelectSpecializationMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectSpecializationMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073AA60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073AA60 MessageFactoryRegistry::RegisterText<CharGenSelectBackgroundMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectBackgroundMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073AB20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073AB20 MessageFactoryRegistry::RegisterText<CharGenStartAppearanceSceneMessage>
template void MessageFactoryRegistry::RegisterText<CharGenStartAppearanceSceneMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073ABE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073ABE0 MessageFactoryRegistry::RegisterText<CharGenSelectAppearanceAndSoundSetMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectAppearanceAndSoundSetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x0073ACA0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073ACA0 MessageFactoryRegistry::RegisterText<CharGenSelectNameMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSelectNameMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073AD60_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073AD60 MessageFactoryRegistry::RegisterText<CharGenUpdateBeardMessage>
template void MessageFactoryRegistry::RegisterText<CharGenUpdateBeardMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073AE20_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073AE20 MessageFactoryRegistry::RegisterText<CharGenUploadInfoMessage>
template void MessageFactoryRegistry::RegisterText<CharGenUploadInfoMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0073AEE0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0073AEE0 MessageFactoryRegistry::RegisterText<CharGenSaveInfoMessage>
template void MessageFactoryRegistry::RegisterText<CharGenSaveInfoMessage>(const ECBase::ECString &name);
