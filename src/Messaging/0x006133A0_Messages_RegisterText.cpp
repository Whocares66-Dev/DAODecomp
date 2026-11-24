#include "GUI/TestSoundSetMessage.h"
#include "ECBase/ECString.h"
#include "Messages/MessageFactoryRegistry.h"

// FUNCTION: 0x006133A0 MessageFactoryRegistry::RegisterText<GUI::TestSoundSetMessage>
template void MessageFactoryRegistry::RegisterText<GUI::TestSoundSetMessage>(const ECBase::ECString& name);
