#include "Messages/MessageFactoryRegistry.h"
#include "GUI/InvokeCallbackMessage.h"

// FUNCTION: 0x00611A20 Messages::BindingTextRegistry::RegisterBindingText<GUI::InvokeCallbackMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<GUI::InvokeCallbackMessage>(
    const ECBase::ECString &name);
