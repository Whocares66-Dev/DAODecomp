#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class UpdateLanguageSelectionMessage {
public:
    static void* Create();
};
}

// FUNCTION: 0x0061DDF0 MessageFactoryRegistry::RegisterText<GUI::UpdateLanguageSelectionMessage>
template void MessageFactoryRegistry::RegisterText<GUI::UpdateLanguageSelectionMessage>(const ECBase::ECString& name);
