#include "RetrieveAchievementListMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00625BD0 MessageFactoryRegistry::RegisterText<RetrieveAchievementListMessage>
template void MessageFactoryRegistry::RegisterText<RetrieveAchievementListMessage>(const ECBase::ECString& name);
