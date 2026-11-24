#include "SaveKeyFrameMessage.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x00786C60 MessageFactoryRegistry::RegisterText<SaveKeyFrameMessage>
template void MessageFactoryRegistry::RegisterText<SaveKeyFrameMessage>(const ECBase::ECString& name);
