#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class ShowCraftingGUIMessage {
public:
    static void* Create();
};
}

// FUNCTION: 0x006120E0 MessageFactoryRegistry::RegisterText<GUI::ShowCraftingGUIMessage>
template void MessageFactoryRegistry::RegisterText<GUI::ShowCraftingGUIMessage>(const ECBase::ECString& name);
