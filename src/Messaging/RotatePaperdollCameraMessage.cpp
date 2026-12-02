#include "RotatePaperdollCameraMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RotatePaperdollCameraMessage::s_classInfo = {-1, 0};
int RotatePaperdollCameraMessage::GetType::s_guard;

namespace Messages
{
extern int s_classInfo[1];
}

// From src/Messaging/0x00605CE0_RotatePaperdollCameraMessage_GetType.cpp
// FUNCTION: 0x00605CE0
void *RotatePaperdollCameraMessage::GetType()
{
    static int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        RotatePaperdollCameraMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &RotatePaperdollCameraMessage::s_classInfo;
}

// From src/Messaging/0x00605D10_RotatePaperdollCameraMessage_InitType.cpp
// FUNCTION: 0x00605D10
void RotatePaperdollCameraMessage::InitType()
{
    if ((RotatePaperdollCameraMessage::GetType::s_guard & 1) == 0)
    {
        RotatePaperdollCameraMessage::GetType::s_guard = RotatePaperdollCameraMessage::GetType::s_guard | 1;
        RotatePaperdollCameraMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00607B00_RotatePaperdollCameraMessage_Create.cpp
// FUNCTION: 0x00607B00
void *RotatePaperdollCameraMessage::Create()
{
    return new RotatePaperdollCameraMessage();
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
