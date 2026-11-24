#include "CursorMovedMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007831E0 MessageFactoryRegistry::RegisterText<CursorMovedMessage>
template void MessageFactoryRegistry::RegisterText<CursorMovedMessage>(const ECBase::ECString& name);
