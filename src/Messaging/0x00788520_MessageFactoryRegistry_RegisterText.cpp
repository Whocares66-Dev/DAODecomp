#include "DisplayContextMenuMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00788520 MessageFactoryRegistry::RegisterText<DisplayContextMenuMessage>
template void MessageFactoryRegistry::RegisterText<DisplayContextMenuMessage>(const ECBase::ECString& name);
