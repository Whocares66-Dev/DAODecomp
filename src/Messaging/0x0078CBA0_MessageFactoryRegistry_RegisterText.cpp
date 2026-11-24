#include "ClearPartyPickerMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078CBA0 MessageFactoryRegistry::RegisterText<ClearPartyPickerMessage>
template void MessageFactoryRegistry::RegisterText<ClearPartyPickerMessage>(const ECBase::ECString& name);
