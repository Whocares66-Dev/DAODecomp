#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class CenterOnObjectUnderCursorMessage {
public:
    static void Create();
};
}

// FUNCTION: 0x00781860 Messages::BindingTextRegistry::RegisterBindingText<GUI::CenterOnObjectUnderCursorMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<GUI::CenterOnObjectUnderCursorMessage>(const ECBase::ECString& name);
