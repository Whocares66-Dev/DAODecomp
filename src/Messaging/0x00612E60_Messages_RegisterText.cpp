#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class RotatePaperdollRightMessage {
public:
    static void* Create();
};
}

// FUNCTION: 0x00612E60 MessageFactoryRegistry::RegisterText<GUI::RotatePaperdollRightMessage>
template void MessageFactoryRegistry::RegisterText<GUI::RotatePaperdollRightMessage>(const ECBase::ECString& name);
