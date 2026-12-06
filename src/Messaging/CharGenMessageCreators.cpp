// CharGen message Create() and Clone() COMDAT wave (0x007FC550..0x007FCA20).
// In GOG these sit inside GUICharGenBase.cpp right after 0x007FC540 (GUICharGenBase::HandleMessage_ResetMessage).

#include "PCH/GUIPCH.h"
#include "AutoLevelUpMessage.h"
#include "CharGenAssignAttributeMessage.h"
#include "CharGenStartMessage.h"
#include "ResetMessage.h"
#include "CharGenEndMessage.h"
#include "CharGenAssignAbilityMessage.h"

// From src/Messaging/0x007FC550_CharGenStartMessage_Create.cpp
// FUNCTION: 0x007FC550
void *CharGenStartMessage::Create()
{
    CharGenStartMessage *result = 0;
    CharGenStartMessage *p = new CharGenStartMessage();
    result = p;
    return result;
}

// From src/Messaging/0x007FC5D0_ResetMessage_Create.cpp
// FUNCTION: 0x007FC5D0
void *ResetMessage::Create()
{
    return new ResetMessage();
}

// From src/Messaging/0x007FC630_CharGenEndMessage_Create.cpp
// FUNCTION: 0x007FC630
void *CharGenEndMessage::Create()
{
    return new CharGenEndMessage();
}

// From src/Messaging/0x007FC6B0_CharGenAssignAttributeMessage_Create.cpp
// FUNCTION: 0x007FC6B0
void *CharGenAssignAttributeMessage::Create()
{
    CharGenAssignAttributeMessage *p = new CharGenAssignAttributeMessage();
    return p;
}

// From src/Messaging/0x007FC730_CharGenAssignAbilityMessage_Create.cpp
// FUNCTION: 0x007FC730
void *CharGenAssignAbilityMessage::Create()
{
    return new CharGenAssignAbilityMessage();
}

// From src/Messaging/0x007FC7B0_AutoLevelUpMessage_Create.cpp
// FUNCTION: 0x007FC7B0
void *AutoLevelUpMessage::Create()
{
    return new AutoLevelUpMessage();
}

// From src/Messaging/0x007FC830_CharGenStartMessage_Clone.cpp
// FUNCTION: 0x007FC830
void *CharGenStartMessage::Clone()
{
    return new CharGenStartMessage(*this);
}

// From src/Messaging/0x007FC8A0_CharGenEndMessage_Clone.cpp
// FUNCTION: 0x007FC8A0
void *CharGenEndMessage::Clone()
{
    return new CharGenEndMessage(*this);
}

// From src/Messaging/0x007FC920_CharGenAssignAttributeMessage_Clone.cpp
// FUNCTION: 0x007FC920
void *CharGenAssignAttributeMessage::Clone()
{
    return new CharGenAssignAttributeMessage(*this);
}

// From src/Messaging/0x007FC9A0_CharGenAssignAbilityMessage_Clone.cpp
// FUNCTION: 0x007FC9A0
void *CharGenAssignAbilityMessage::Clone()
{
    return new CharGenAssignAbilityMessage(*this);
}

// From src/Messaging/0x007FCA20_ResetMessage_Clone.cpp
// FUNCTION: 0x007FCA20
void *ResetMessage::Clone()
{
    return new ResetMessage(*this);
}
