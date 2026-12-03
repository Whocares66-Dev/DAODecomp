// The original translation unit of the object 0x00735B30..0x00735B90 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CharGenResetCreatureMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenResetCreatureMessage::s_classInfo = {-1, 0};

unsigned int CharGenResetCreatureMessage::GetType::s_guard;

// From src/Messaging/0x00735B30_CharGenResetCreatureMessage_Create.cpp
// FUNCTION: 0x00735B30
void *CharGenResetCreatureMessage::Create()
{
    return new CharGenResetCreatureMessage();
}
