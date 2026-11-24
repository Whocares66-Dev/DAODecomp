#include "CommitOptionsMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078B6A0 MessageFactoryRegistry::RegisterText<CommitOptionsMessage>
template void MessageFactoryRegistry::RegisterText<CommitOptionsMessage>(const ECBase::ECString& name);
