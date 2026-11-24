#include "GUI/GoToStoreMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00612920 MessageFactoryRegistry::RegisterText<GUI::GoToStoreMessage>
template void MessageFactoryRegistry::RegisterText<GUI::GoToStoreMessage>(const ECBase::ECString& name);
