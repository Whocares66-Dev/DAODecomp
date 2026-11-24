#include "Messages/MessageFactoryRegistry.h"

namespace Messages {
class ToggleFullPartySelectMessage {
public:
    static void Create();
};
}

// FUNCTION: 0x00780F60 Messages::BindingTextRegistry::RegisterBindingText<Messages::ToggleFullPartySelectMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<Messages::ToggleFullPartySelectMessage>(const ECBase::ECString& name);
