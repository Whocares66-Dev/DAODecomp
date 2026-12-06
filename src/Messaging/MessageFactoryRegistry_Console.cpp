#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "GUI/PrintToConsoleMessage.h"
#include "GUI/PrintToLogMessage.h"
#include "GUI/PrintToLogWindowMessage.h"
#include "GUI/RunConsoleCommandMessage.h"
#include "GUI/RunClientScriptMessage.h"
#include "GUI/RunScriptMessage.h"
#include "GUI/SetCursorMessage.h"

// From src/Messaging/0x00525EF0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00525EF0 MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>
template void MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00525FB0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00525FB0 MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>
template void MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00526070_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00526070 MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>
template void MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00526130_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00526130 MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>
template void MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>(const ECBase::ECString &name);

// From src/Messaging/0x005261F0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x005261F0 MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>
template void MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>(const ECBase::ECString &name);

// From src/Messaging/0x005262B0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x005262B0 MessageFactoryRegistry::RegisterText<GUI::RunScriptMessage>
template void MessageFactoryRegistry::RegisterText<GUI::RunScriptMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00526370_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00526370 MessageFactoryRegistry::RegisterText<GUI::SetCursorMessage>
template void MessageFactoryRegistry::RegisterText<GUI::SetCursorMessage>(const ECBase::ECString &name);
