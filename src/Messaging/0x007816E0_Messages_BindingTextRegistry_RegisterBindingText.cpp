#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class CenterOnMainPartyMemberMessage {
public:
    static void Create();
};
}

// FUNCTION: 0x007816E0 Messages::BindingTextRegistry::RegisterBindingText<GUI::CenterOnMainPartyMemberMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<GUI::CenterOnMainPartyMemberMessage>(const ECBase::ECString& name);
