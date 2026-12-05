// The original translation unit of the object 0x00605C40..0x0060A3E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "RotatePaperdollLeftMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include "RotatePaperdollRightMessage.h"
#include "RotatePaperdollCameraMessage.h"
#include "UpdatePortraitMessage.h"
#include "RepairItemMessage.h"
#include "AttachRuneToItemMessage.h"
#include "DetachRuneFromItemMessage.h"
#include "SetSoundSetMessage.h"

Messages::ClassInfo RotatePaperdollLeftMessage::s_classInfo = {-1, 0};

unsigned int RotatePaperdollLeftMessage::GetType::s_guard;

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

// From src/Messaging/0x00607A20_RotatePaperdollLeftMessage_Create.cpp
// FUNCTION: 0x00607A20
void *RotatePaperdollLeftMessage::Create()
{
    return new RotatePaperdollLeftMessage();
}

// From src/Messaging/0x00607A90_RotatePaperdollRightMessage_Create.cpp
// FUNCTION: 0x00607A90
void *RotatePaperdollRightMessage::Create()
{
    return new RotatePaperdollRightMessage();
}

// From src/Messaging/0x00607B00_RotatePaperdollCameraMessage_Create.cpp
// FUNCTION: 0x00607B00
void *RotatePaperdollCameraMessage::Create()
{
    return new RotatePaperdollCameraMessage();
}

// From src/Messaging/0x00607B70_UpdatePortraitMessage_Create.cpp
// FUNCTION: 0x00607B70
void *UpdatePortraitMessage::Create()
{
    return new UpdatePortraitMessage;
}

// From src/Messaging/0x00607BD0_RepairItemMessage_Create.cpp
// FUNCTION: 0x00607BD0
void *RepairItemMessage::Create()
{
    return new RepairItemMessage();
}

// From src/Messaging/0x00607C30_AttachRuneToItemMessage_Create.cpp
// FUNCTION: 0x00607C30
void *AttachRuneToItemMessage::Create()
{
    return new AttachRuneToItemMessage();
}

// From src/Messaging/0x00607CB0_DetachRuneFromItemMessage_Create.cpp
// FUNCTION: 0x00607CB0
void *DetachRuneFromItemMessage::Create()
{
    DetachRuneFromItemMessage *p = new DetachRuneFromItemMessage();
    return p;
}

// From src/Messaging/0x00607D30_SetSoundSetMessage_Create.cpp
// FUNCTION: 0x00607D30
void *SetSoundSetMessage::Create()
{
    return new SetSoundSetMessage();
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

// Read: the exe folds this body with Messages::Message::Read_* (0x00734520)
void RotatePaperdollLeftMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadFloat(&angle);
}
