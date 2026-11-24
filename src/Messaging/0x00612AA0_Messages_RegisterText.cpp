#include "GUI/GoToOnlineProfileMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00612AA0 MessageFactoryRegistry::RegisterText<GUI::GoToOnlineProfileMessage>
template void MessageFactoryRegistry::RegisterText<GUI::GoToOnlineProfileMessage>(const ECBase::ECString& name);
