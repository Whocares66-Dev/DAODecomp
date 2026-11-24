#include "GUI/ShowDialogBoxMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00612C20 MessageFactoryRegistry::RegisterText<GUI::ShowDialogBoxMessage>
template void MessageFactoryRegistry::RegisterText<GUI::ShowDialogBoxMessage>(const ECBase::ECString& name);
