#include "SetClientOptionMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078B520 MessageFactoryRegistry::RegisterText<SetClientOptionMessage>
template void MessageFactoryRegistry::RegisterText<SetClientOptionMessage>(const ECBase::ECString& name);
