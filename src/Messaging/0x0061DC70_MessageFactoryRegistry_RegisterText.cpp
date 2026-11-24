#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

namespace GUI {
class BeginAccountCreationFlowMessage {
public:
    static void* Create();
};
}

// FUNCTION: 0x0061DC70 MessageFactoryRegistry::RegisterText<GUI::BeginAccountCreationFlowMessage>
template void MessageFactoryRegistry::RegisterText<GUI::BeginAccountCreationFlowMessage>(const ECBase::ECString& name);
