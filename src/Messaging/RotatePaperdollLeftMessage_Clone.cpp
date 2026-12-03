// The original translation unit of the object 0x0060A300..0x0060A3E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "RotatePaperdollLeftMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RotatePaperdollLeftMessage::s_classInfo = {-1, 0};

unsigned int RotatePaperdollLeftMessage::GetType::s_guard;

namespace Messages
{
extern int s_classInfo[1];

}

// From src/Messaging/0x0060A300_RotatePaperdollLeftMessage_Clone.cpp
// FUNCTION: 0x0060A300
void *RotatePaperdollLeftMessage::Clone()
{
    return new RotatePaperdollLeftMessage(*this);
}

// From src/Messaging/0x0060A370_RotatePaperdollLeftMessage_GetName.cpp
// FUNCTION: 0x0060A370
void *RotatePaperdollLeftMessage::GetName()
{
    static ECBase::ECString s_name(L"RotatePaperdollLeftMessage");
    return &s_name;
}
