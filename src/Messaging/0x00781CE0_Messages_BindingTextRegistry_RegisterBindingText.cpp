#include "Messages/MessageFactoryRegistry.h"

namespace Messages {
class AcceptChantersQuestMessage {
public:
    static void Create();
};
}

// FUNCTION: 0x00781CE0 Messages::BindingTextRegistry::RegisterBindingText<Messages::AcceptChantersQuestMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<Messages::AcceptChantersQuestMessage>(const ECBase::ECString& name);
