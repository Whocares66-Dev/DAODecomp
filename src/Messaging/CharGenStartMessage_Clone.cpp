// The original translation unit of the object 0x007FC830..0x007FCA90 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CharGenStartMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenStartMessage::s_classInfo = {-1, 0};

unsigned int CharGenStartMessage::GetType::s_guard;

#include "CharGenEndMessage.h"

Messages::ClassInfo CharGenEndMessage::s_classInfo = {-1, 0};

unsigned int CharGenEndMessage::GetType::s_guard;

#include "CharGenAssignAttributeMessage.h"
#include "Messages/DataStream.h"

#include "CharGenAssignAbilityMessage.h"

#include "ResetMessage.h"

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
