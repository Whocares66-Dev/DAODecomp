#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class CenterOnObjectMessage {
public:
    static void Create();
};
}

// FUNCTION: 0x007819E0 Messages::BindingTextRegistry::RegisterBindingText<GUI::CenterOnObjectMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<GUI::CenterOnObjectMessage>(const ECBase::ECString& name);
