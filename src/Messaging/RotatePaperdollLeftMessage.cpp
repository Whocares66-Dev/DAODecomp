// The original translation unit of the object 0x00607A20..0x00607DA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "RotatePaperdollLeftMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

namespace Messages
{
extern int s_classInfo[1];

}

#include "RotatePaperdollRightMessage.h"

#include "RotatePaperdollCameraMessage.h"

#include "UpdatePortraitMessage.h"

#include "RepairItemMessage.h"

#include "AttachRuneToItemMessage.h"

#include "DetachRuneFromItemMessage.h"

#include "SetSoundSetMessage.h"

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

// Read: the exe folds this body with Messages::Message::Read_* (0x00734520)
void RotatePaperdollLeftMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadFloat(&angle);
}
