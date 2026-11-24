#include "GUI/StartDraggingMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00613520 MessageFactoryRegistry::RegisterText<GUI::StartDraggingMessage>
template void MessageFactoryRegistry::RegisterText<GUI::StartDraggingMessage>(const ECBase::ECString& name);
