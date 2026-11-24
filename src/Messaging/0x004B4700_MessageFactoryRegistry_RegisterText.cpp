#include "RefreshBalanceAndEntitlementsMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x004B4700 MessageFactoryRegistry::RegisterText<RefreshBalanceAndEntitlementsMessage>
template void MessageFactoryRegistry::RegisterText<RefreshBalanceAndEntitlementsMessage>(const ECBase::ECString& name);
