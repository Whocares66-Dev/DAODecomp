#include "SkipCutsceneMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x0078A4A0 MessageFactoryRegistry::RegisterText<SkipCutsceneMessage>
template void MessageFactoryRegistry::RegisterText<SkipCutsceneMessage>(const ECBase::ECString& name);
