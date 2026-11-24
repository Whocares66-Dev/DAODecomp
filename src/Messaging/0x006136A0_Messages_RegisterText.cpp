#include "GUI/DialogBoxClosedMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x006136A0 MessageFactoryRegistry::RegisterText<GUI::DialogBoxClosedMessage>
template void MessageFactoryRegistry::RegisterText<GUI::DialogBoxClosedMessage>(const ECBase::ECString& name);
