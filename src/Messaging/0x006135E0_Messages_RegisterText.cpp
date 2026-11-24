#include "GUI/StopDraggingMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x006135E0 MessageFactoryRegistry::RegisterText<GUI::StopDraggingMessage>
template void MessageFactoryRegistry::RegisterText<GUI::StopDraggingMessage>(const ECBase::ECString& name);
