#include "GUI/ForceInventoryRefreshMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00613760 MessageFactoryRegistry::RegisterText<GUI::ForceInventoryRefreshMessage>
template void MessageFactoryRegistry::RegisterText<GUI::ForceInventoryRefreshMessage>(const ECBase::ECString& name);
