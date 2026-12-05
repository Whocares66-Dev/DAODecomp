#include "PCH/GamePCH.h"
#include <windows.h>
#include "CreatureProperty.h"
#include "CreatureProperties.h"
#include "AcquireItemMessage.h"
#include "CCParty.h"
#include "CCItem.h"
#include "CCPlaceable.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<CCPlaceable, AcquireItemMessage, &CCPlaceable::HandleMessage>
    AcquireItemHandler;

template <> inline AcquireItemHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (CCPlaceable::*)(const AcquireItemMessage &)>(&CCPlaceable::HandleMessage));
}

// From src/Game/0x0062F1F0_CCParty_HandleMessage_ToggleHoldPartyMessage.cpp
// FUNCTION: 0x0062F1F0
bool CCParty::HandleMessage_ToggleHoldPartyMessage(void *message)
{
    holdPositions.Set(!holdPositions.Get());
    return true;
}
