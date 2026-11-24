#include "RawInputMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078C360 Messages::BindingTextRegistry::RegisterBindingText<RawInputMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<RawInputMessage>(const ECBase::ECString& name);
