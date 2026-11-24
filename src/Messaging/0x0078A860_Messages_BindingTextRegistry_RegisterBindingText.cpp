#include "RimLoadedMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078A860 Messages::BindingTextRegistry::RegisterBindingText<RimLoadedMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<RimLoadedMessage>(const ECBase::ECString& name);
