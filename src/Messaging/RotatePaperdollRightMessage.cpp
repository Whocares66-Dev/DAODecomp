#include "PCH/GUIPCH.h"
#include "RotatePaperdollRightMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RotatePaperdollRightMessage::s_classInfo = {-1, 0};
unsigned int RotatePaperdollRightMessage::GetType::s_guard;

namespace Messages
{
extern int s_classInfo[1];
}

// From src/Messaging/0x00605C90_RotatePaperdollRightMessage_GetType.cpp
// FUNCTION: 0x00605C90
void *RotatePaperdollRightMessage::GetType()
{
    if ((RotatePaperdollRightMessage::GetType::s_guard & 1) == 0)
    {
        RotatePaperdollRightMessage::GetType::s_guard = RotatePaperdollRightMessage::GetType::s_guard | 1;
        RotatePaperdollRightMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &RotatePaperdollRightMessage::s_classInfo;
}

// From src/Messaging/0x00605CC0_RotatePaperdollRightMessage_InitType.cpp
// FUNCTION: 0x00605CC0
void RotatePaperdollRightMessage::InitType()
{
    if ((RotatePaperdollRightMessage::GetType::s_guard & 1) == 0)
    {
        RotatePaperdollRightMessage::GetType::s_guard = RotatePaperdollRightMessage::GetType::s_guard | 1;
        RotatePaperdollRightMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0060A3E0_RotatePaperdollRightMessage_Clone.cpp
// FUNCTION: 0x0060A3E0
void *RotatePaperdollRightMessage::Clone()
{
    return new RotatePaperdollRightMessage(*this);
}

// From src/Messaging/0x0060A450_RotatePaperdollRightMessage_GetName.cpp
// FUNCTION: 0x0060A450
void *RotatePaperdollRightMessage::GetName()
{
    static ECBase::ECString s_name(L"RotatePaperdollRightMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00734520)
void RotatePaperdollRightMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadFloat(&angle);
}
