#include "DoLoginMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0061D970 MessageFactoryRegistry::RegisterText<DoLoginMessage>
template void MessageFactoryRegistry::RegisterText<DoLoginMessage>(const ECBase::ECString& name);
