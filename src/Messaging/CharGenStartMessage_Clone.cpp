// The original translation unit of the object 0x007FC830..0x007FC8A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CharGenStartMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenStartMessage::s_classInfo = {-1, 0};

unsigned int CharGenStartMessage::GetType::s_guard;

// From src/Messaging/0x007FC830_CharGenStartMessage_Clone.cpp
// FUNCTION: 0x007FC830
void *CharGenStartMessage::Clone()
{
    return new CharGenStartMessage(*this);
}
