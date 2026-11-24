#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class RepairItemMessage {
public:
    static void* Create();
};
}

// FUNCTION: 0x006130A0 MessageFactoryRegistry::RegisterText<GUI::RepairItemMessage>
template void MessageFactoryRegistry::RegisterText<GUI::RepairItemMessage>(const ECBase::ECString& name);
