#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "OnMinimapScaleChangedMessage.h"

// FUNCTION: 0x006872A0 MessageFactoryRegistry::RegisterText<OnMinimapScaleChangedMessage>
template void MessageFactoryRegistry::RegisterText<OnMinimapScaleChangedMessage>(const ECBase::ECString &name);
