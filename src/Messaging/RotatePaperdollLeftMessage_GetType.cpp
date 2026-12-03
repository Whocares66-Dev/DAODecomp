// The original translation unit of the object 0x00605C40..0x00605C90 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "RotatePaperdollLeftMessage.h"
#include "ECBase/ECString.h"

namespace Messages
{
extern int s_classInfo[1];

}

// From src/Messaging/0x00605C40_RotatePaperdollLeftMessage_GetType.cpp
// FUNCTION: 0x00605C40
void *RotatePaperdollLeftMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00605C70_RotatePaperdollLeftMessage_InitType.cpp
// FUNCTION: 0x00605C70
void RotatePaperdollLeftMessage::InitType()
{
    if ((RotatePaperdollLeftMessage::GetType::s_guard & 1) == 0)
    {
        RotatePaperdollLeftMessage::GetType::s_guard = RotatePaperdollLeftMessage::GetType::s_guard | 1;
        RotatePaperdollLeftMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}
