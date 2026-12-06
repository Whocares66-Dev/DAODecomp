#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "SetCameraPresetMessage.h"

// FUNCTION: 0x007BBD40 MessageFactoryRegistry::RegisterText<SetCameraPresetMessage>
template void MessageFactoryRegistry::RegisterText<SetCameraPresetMessage>(const ECBase::ECString &name);
