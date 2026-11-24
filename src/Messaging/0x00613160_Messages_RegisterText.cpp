#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class AttachRuneToItemMessage {
public:
    static void* Create();
};
}

// FUNCTION: 0x00613160 MessageFactoryRegistry::RegisterText<GUI::AttachRuneToItemMessage>
template void MessageFactoryRegistry::RegisterText<GUI::AttachRuneToItemMessage>(const ECBase::ECString& name);
