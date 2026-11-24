#include "Messages/MessageFactoryRegistry.h"

class LoadExternalSaveMessage {
public:
    static void Create();
};

// FUNCTION: 0x00786A20 Messages::BindingTextRegistry::RegisterBindingText<LoadExternalSaveMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<LoadExternalSaveMessage>(const ECBase::ECString& name);
