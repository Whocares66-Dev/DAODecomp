#include "UpdateCountrySelectionMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0061DD30 MessageFactoryRegistry::RegisterText<UpdateCountrySelectionMessage>
template void MessageFactoryRegistry::RegisterText<UpdateCountrySelectionMessage>(const ECBase::ECString& name);
