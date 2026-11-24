#include "AddInDetailsMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x007240C0 MessageFactoryRegistry::RegisterText<AddInDetailsMessage>
template void MessageFactoryRegistry::RegisterText<AddInDetailsMessage>(const ECBase::ECString& name);
