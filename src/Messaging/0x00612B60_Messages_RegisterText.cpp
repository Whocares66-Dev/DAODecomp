#include "GUI/GoToForgotPasswordMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00612B60 MessageFactoryRegistry::RegisterText<GUI::GoToForgotPasswordMessage>
template void MessageFactoryRegistry::RegisterText<GUI::GoToForgotPasswordMessage>(const ECBase::ECString& name);
