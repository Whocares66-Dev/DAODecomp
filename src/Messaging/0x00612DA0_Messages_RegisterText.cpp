#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class RotatePaperdollLeftMessage {
public:
    static void* Create();
};
}

// FUNCTION: 0x00612DA0 MessageFactoryRegistry::RegisterText<GUI::RotatePaperdollLeftMessage>
template void MessageFactoryRegistry::RegisterText<GUI::RotatePaperdollLeftMessage>(const ECBase::ECString& name);
