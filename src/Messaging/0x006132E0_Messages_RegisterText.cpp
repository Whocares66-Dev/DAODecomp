#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class SetSoundSetMessage {
public:
    static void* Create();
};
}

// FUNCTION: 0x006132E0 MessageFactoryRegistry::RegisterText<GUI::SetSoundSetMessage>
template void MessageFactoryRegistry::RegisterText<GUI::SetSoundSetMessage>(const ECBase::ECString& name);
