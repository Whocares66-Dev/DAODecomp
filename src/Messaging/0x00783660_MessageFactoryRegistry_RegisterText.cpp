#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class GUICursorLeftButtonDblClickMessage {
public:
    static void* Create();
};
}

// FUNCTION: 0x00783660 MessageFactoryRegistry::RegisterText<GUI::GUICursorLeftButtonDblClickMessage>
template void MessageFactoryRegistry::RegisterText<GUI::GUICursorLeftButtonDblClickMessage>(const ECBase::ECString& name);
