#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class UpdatePortraitMessage {
public:
    static void* Create();
};
}

// FUNCTION: 0x00612FE0 MessageFactoryRegistry::RegisterText<GUI::UpdatePortraitMessage>
template void MessageFactoryRegistry::RegisterText<GUI::UpdatePortraitMessage>(const ECBase::ECString& name);
