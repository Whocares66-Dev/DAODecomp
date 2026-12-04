#include <windows.h>
#include "CreatureProperty.h"
#include "CreatureProperties.h"
#include "AcquireItemMessage.h"
#include "CCParty.h"
#include "CCItem.h"
#include "CCPlaceable.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

__forceinline Messages::Private::MessageHandler::MessageHandler()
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

// From src/Game/0x006AE360_CCItem_HasReservation.cpp
// FUNCTION: 0x006AE360
bool CCItem::HasReservation(unsigned int creatureId)
{
    return reservations.VectorContains(creatureId);
}

// From src/Game/0x0074FDB0_CCPlaceable_RegisterHandler_AcquireItemMessage.cpp
// FUNCTION: 0x0074FDB0
void CCPlaceable::RegisterHandler_AcquireItemMessage()
{
    AcquireItemHandler *h = (AcquireItemHandler *)::operator new(0x10);
    if (h != 0)
    {
        h->AcquireItemHandler::MemberFunctionMessageHandler();
    }
    else
    {
        h = 0;
    }
    if ((AcquireItemMessage::GetType::s_guard & 1) == 0)
    {
        AcquireItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcquireItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &AcquireItemMessage::s_classInfo, h);
}
