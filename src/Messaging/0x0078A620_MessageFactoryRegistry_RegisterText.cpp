#include "SkipMovieMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078A620 MessageFactoryRegistry::RegisterText<SkipMovieMessage>
template void MessageFactoryRegistry::RegisterText<SkipMovieMessage>(const ECBase::ECString& name);
