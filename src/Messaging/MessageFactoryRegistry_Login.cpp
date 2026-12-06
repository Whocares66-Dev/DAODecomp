#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "DoLoginMessage.h"
#include "DoLogoutMessage.h"
#include "DoCancelLoginMessage.h"
#include "ErrorResultMessage.h"
#include "BeginAccountCreationFlowMessage.h"
#include "UpdateCountrySelectionMessage.h"
#include "UpdateLanguageSelectionMessage.h"
#include "DoCreateAccountMessage.h"
#include "CancelAccountCreationMessage.h"
#include "ViewTOSMessage.h"
#include "CancelTOSMessage.h"
#include "AcceptTOSMessage.h"
#include "HandleOptionChangesMessage.h"
#include "SetForwardingIdMessage.h"

// From src/Messaging/0x0061D970_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061D970 MessageFactoryRegistry::RegisterText<DoLoginMessage>
template void MessageFactoryRegistry::RegisterText<DoLoginMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061DA30_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DA30 MessageFactoryRegistry::RegisterText<DoLogoutMessage>
template void MessageFactoryRegistry::RegisterText<DoLogoutMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061DAF0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DAF0 MessageFactoryRegistry::RegisterText<DoCancelLoginMessage>
template void MessageFactoryRegistry::RegisterText<DoCancelLoginMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061DBB0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DBB0 MessageFactoryRegistry::RegisterText<ErrorResultMessage>
template void MessageFactoryRegistry::RegisterText<ErrorResultMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061DC70_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DC70 MessageFactoryRegistry::RegisterText<BeginAccountCreationFlowMessage>
template void MessageFactoryRegistry::RegisterText<BeginAccountCreationFlowMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061DD30_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DD30 MessageFactoryRegistry::RegisterText<UpdateCountrySelectionMessage>
template void MessageFactoryRegistry::RegisterText<UpdateCountrySelectionMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061DDF0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DDF0 MessageFactoryRegistry::RegisterText<UpdateLanguageSelectionMessage>
template void MessageFactoryRegistry::RegisterText<UpdateLanguageSelectionMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061DEB0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DEB0 MessageFactoryRegistry::RegisterText<DoCreateAccountMessage>
template void MessageFactoryRegistry::RegisterText<DoCreateAccountMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061DF70_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061DF70 MessageFactoryRegistry::RegisterText<CancelAccountCreationMessage>
template void MessageFactoryRegistry::RegisterText<CancelAccountCreationMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061E030_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061E030 MessageFactoryRegistry::RegisterText<ViewTOSMessage>
template void MessageFactoryRegistry::RegisterText<ViewTOSMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061E0F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061E0F0 MessageFactoryRegistry::RegisterText<CancelTOSMessage>
template void MessageFactoryRegistry::RegisterText<CancelTOSMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061E1B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061E1B0 MessageFactoryRegistry::RegisterText<AcceptTOSMessage>
template void MessageFactoryRegistry::RegisterText<AcceptTOSMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061E270_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061E270 MessageFactoryRegistry::RegisterText<HandleOptionChangesMessage>
template void MessageFactoryRegistry::RegisterText<HandleOptionChangesMessage>(const ECBase::ECString &name);

// From src/Messaging/0x0061E330_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x0061E330 MessageFactoryRegistry::RegisterText<SetForwardingIdMessage>
template void MessageFactoryRegistry::RegisterText<SetForwardingIdMessage>(const ECBase::ECString &name);
