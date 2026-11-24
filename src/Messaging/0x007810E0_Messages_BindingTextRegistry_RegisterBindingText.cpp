#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class ToggleHoldPartyMessage {
public:
    static void Create();
};
}

// FUNCTION: 0x007810E0 Messages::BindingTextRegistry::RegisterBindingText<GUI::ToggleHoldPartyMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<GUI::ToggleHoldPartyMessage>(const ECBase::ECString& name);
