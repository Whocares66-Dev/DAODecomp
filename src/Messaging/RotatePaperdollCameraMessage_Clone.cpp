// The original translation unit of the object 0x0060A4C0..0x0060A5A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "RotatePaperdollCameraMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

namespace Messages
{
extern int s_classInfo[1];

}

// From src/Messaging/0x0060A4C0_RotatePaperdollCameraMessage_Clone.cpp
// FUNCTION: 0x0060A4C0
void *RotatePaperdollCameraMessage::Clone()
{
    return new RotatePaperdollCameraMessage(*this);
}

// From src/Messaging/0x0060A530_RotatePaperdollCameraMessage_GetName.cpp
// FUNCTION: 0x0060A530
void *RotatePaperdollCameraMessage::GetName()
{
    static ECBase::ECString s_name(L"RotatePaperdollCameraMessage");
    return &s_name;
}
