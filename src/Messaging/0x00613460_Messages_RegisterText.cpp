#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class PlaySoundSetEntryMessage {
public:
    static void* Create();
};
}

// FUNCTION: 0x00613460 MessageFactoryRegistry::RegisterText<GUI::PlaySoundSetEntryMessage>
template void MessageFactoryRegistry::RegisterText<GUI::PlaySoundSetEntryMessage>(const ECBase::ECString& name);
