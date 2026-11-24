#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class DoCreateAccountMessage {
public:
    static void* Create();
};
}

// FUNCTION: 0x0061DEB0 MessageFactoryRegistry::RegisterText<GUI::DoCreateAccountMessage>
template void MessageFactoryRegistry::RegisterText<GUI::DoCreateAccountMessage>(const ECBase::ECString& name);
