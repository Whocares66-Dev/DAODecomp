#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class DetachRuneFromItemMessage {
public:
    static void* Create();
};
}

// FUNCTION: 0x00613220 MessageFactoryRegistry::RegisterText<GUI::DetachRuneFromItemMessage>
template void MessageFactoryRegistry::RegisterText<GUI::DetachRuneFromItemMessage>(const ECBase::ECString& name);
