#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "RetrieveAchievementListMessage.h"
#include "RetrieveAchievementInfoMessage.h"
#include "ClearAchievementStatusMessage.h"
#include "RetrieveScreenshotListMessage.h"
#include "SelectScreenshotMessage.h"
#include "UploadSelectedScreenshotsMessage.h"
#include "DeleteSelectedScreenshotsMessage.h"
#include "UnselectAllScreenshotsMessage.h"
#include "ScreenshotInfoChangedMessage.h"
#include "GUICanDeleteSSMessage.h"
#include "FilterScreenshotListMessage.h"
#include "LoadScreenshotInfoMessage.h"

// From src/Messaging/0x00625BD0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625BD0 MessageFactoryRegistry::RegisterText<RetrieveAchievementListMessage>
template void MessageFactoryRegistry::RegisterText<RetrieveAchievementListMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00625C90_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625C90 MessageFactoryRegistry::RegisterText<RetrieveAchievementInfoMessage>
template void MessageFactoryRegistry::RegisterText<RetrieveAchievementInfoMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00625D50_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625D50 MessageFactoryRegistry::RegisterText<ClearAchievementStatusMessage>
template void MessageFactoryRegistry::RegisterText<ClearAchievementStatusMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00625E10_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625E10 MessageFactoryRegistry::RegisterText<RetrieveScreenshotListMessage>
template void MessageFactoryRegistry::RegisterText<RetrieveScreenshotListMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00625ED0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625ED0 MessageFactoryRegistry::RegisterText<SelectScreenshotMessage>
template void MessageFactoryRegistry::RegisterText<SelectScreenshotMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00625F90_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00625F90 MessageFactoryRegistry::RegisterText<UploadSelectedScreenshotsMessage>
template void MessageFactoryRegistry::RegisterText<UploadSelectedScreenshotsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00626050_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00626050 MessageFactoryRegistry::RegisterText<DeleteSelectedScreenshotsMessage>
template void MessageFactoryRegistry::RegisterText<DeleteSelectedScreenshotsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00626110_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00626110 MessageFactoryRegistry::RegisterText<UnselectAllScreenshotsMessage>
template void MessageFactoryRegistry::RegisterText<UnselectAllScreenshotsMessage>(const ECBase::ECString &name);

// From src/Messaging/0x006261D0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x006261D0 MessageFactoryRegistry::RegisterText<ScreenshotInfoChangedMessage>
template void MessageFactoryRegistry::RegisterText<ScreenshotInfoChangedMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00626290_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00626290 MessageFactoryRegistry::RegisterText<GUICanDeleteSSMessage>
template void MessageFactoryRegistry::RegisterText<GUICanDeleteSSMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00626350_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00626350 MessageFactoryRegistry::RegisterText<FilterScreenshotListMessage>
template void MessageFactoryRegistry::RegisterText<FilterScreenshotListMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00626410_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00626410 MessageFactoryRegistry::RegisterText<LoadScreenshotInfoMessage>
template void MessageFactoryRegistry::RegisterText<LoadScreenshotInfoMessage>(const ECBase::ECString &name);
