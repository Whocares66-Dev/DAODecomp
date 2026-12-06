#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "ShowItemExamineMessage.h"

// From src/Messaging/0x007203A0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007203A0 MessageFactoryRegistry::RegisterText<ShowItemExamineMessage>
template void MessageFactoryRegistry::RegisterText<ShowItemExamineMessage>(const ECBase::ECString &name);
