#include "CharGenEndMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenEndMessage::s_classInfo = {-1, 0};
unsigned int CharGenEndMessage::GetType::s_guard;

// From src/Messaging/0x007FC630_CharGenEndMessage_Create.cpp
// FUNCTION: 0x007FC630
void *CharGenEndMessage::Create()
{
    return new CharGenEndMessage();
}

// From src/Messaging/0x007FC8A0_CharGenEndMessage_Clone.cpp
// FUNCTION: 0x007FC8A0
void *CharGenEndMessage::Clone()
{
    return new CharGenEndMessage(*this);
}
