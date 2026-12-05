// The original translation unit of the object 0x00605CE0..0x0060A5A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "RotatePaperdollCameraMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo RotatePaperdollCameraMessage::s_classInfo = {-1, 0};

int RotatePaperdollCameraMessage::GetType::s_guard;

namespace Messages
{
extern int s_classInfo[1];

}

#include "GUI/StartDraggingMessage.h"
#include "GUI/StopDraggingMessage.h"
#include "GUI/DialogBoxClosedMessage.h"

// From src/Messaging/0x00605CE0_RotatePaperdollCameraMessage_GetType.cpp
// FUNCTION: 0x00605CE0
void *RotatePaperdollCameraMessage::GetType()
{
    if ((RotatePaperdollCameraMessage::GetType::s_guard & 1) == 0)
    {
        RotatePaperdollCameraMessage::GetType::s_guard = RotatePaperdollCameraMessage::GetType::s_guard | 1;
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

// the exe folds this body with 0x00605D30
void RotatePaperdollCameraMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadFloat(&yawDelta);
    input->ReadFloat(&pitchDelta);
}

// FUNCTION: 0x00605D30
void GUI::StartDraggingMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadFloat(&x);
    input->ReadFloat(&y);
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
