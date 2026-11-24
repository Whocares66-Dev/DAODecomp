#include "ClearAchievementStatusMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00625D50 MessageFactoryRegistry::RegisterText<ClearAchievementStatusMessage>
template void MessageFactoryRegistry::RegisterText<ClearAchievementStatusMessage>(const ECBase::ECString& name);
