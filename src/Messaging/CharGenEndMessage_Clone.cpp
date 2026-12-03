// The original translation unit of the object 0x007FC8A0..0x007FC920 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CharGenEndMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenEndMessage::s_classInfo = {-1, 0};

unsigned int CharGenEndMessage::GetType::s_guard;

// From src/Messaging/0x007FC8A0_CharGenEndMessage_Clone.cpp
// FUNCTION: 0x007FC8A0
void *CharGenEndMessage::Clone()
{
    return new CharGenEndMessage(*this);
}
