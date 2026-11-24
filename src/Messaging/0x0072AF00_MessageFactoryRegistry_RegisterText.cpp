#include "TestMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0072AF00 MessageFactoryRegistry::RegisterText<TestMessage>
template void MessageFactoryRegistry::RegisterText<TestMessage>(const ECBase::ECString& name);
