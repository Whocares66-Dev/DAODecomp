#include "AddInStatusMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00724180 MessageFactoryRegistry::RegisterText<AddInStatusMessage>
template void MessageFactoryRegistry::RegisterText<AddInStatusMessage>(const ECBase::ECString& name);
