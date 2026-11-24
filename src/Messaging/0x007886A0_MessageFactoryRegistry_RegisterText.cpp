#include "HideContextMenuMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007886A0 MessageFactoryRegistry::RegisterText<HideContextMenuMessage>
template void MessageFactoryRegistry::RegisterText<HideContextMenuMessage>(const ECBase::ECString& name);
