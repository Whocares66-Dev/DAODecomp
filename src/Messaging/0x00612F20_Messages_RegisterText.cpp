#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class RotatePaperdollCameraMessage {
public:
    static void* Create();
};
}

// FUNCTION: 0x00612F20 MessageFactoryRegistry::RegisterText<GUI::RotatePaperdollCameraMessage>
template void MessageFactoryRegistry::RegisterText<GUI::RotatePaperdollCameraMessage>(const ECBase::ECString& name);
