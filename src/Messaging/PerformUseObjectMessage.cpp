#include "PCH/GUIPCH.h"
#include "PerformUseObjectMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo PerformUseObjectMessage::s_classInfo = {-1, 0};
unsigned int PerformUseObjectMessage::GetType::s_guard;

// From src/Messaging/0x00773B30_PerformUseObjectMessage_GetType.cpp
// FUNCTION: 0x00773B30
void *PerformUseObjectMessage::GetType()
{
    if ((PerformUseObjectMessage::GetType::s_guard & 1) == 0)
    {
        PerformUseObjectMessage::GetType::s_guard = PerformUseObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773B70_PerformUseObjectMessage_InitType.cpp
// FUNCTION: 0x00773B70
void PerformUseObjectMessage::InitType()
{
    if ((PerformUseObjectMessage::GetType::s_guard & 1) == 0)
    {
        PerformUseObjectMessage::GetType::s_guard = PerformUseObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0077CFF0_PerformUseObjectMessage_Clone.cpp
// FUNCTION: 0x0077CFF0
void *PerformUseObjectMessage::Clone()
{
    return new PerformUseObjectMessage(*this);
}

inline PerformUseObjectMessage::PerformUseObjectMessage(const PerformUseObjectMessage &other)
    : Messages::GameMessage(other)
{
    actorId = other.actorId;
    targetId = other.targetId;
    actionType = other.actionType;
}

// From src/Messaging/0x0077D070_PerformUseObjectMessage_GetName.cpp
// FUNCTION: 0x0077D070
void *PerformUseObjectMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformUseObjectMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformUseObjectMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformUseObjectMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformUseObjectMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformUseObjectMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00773BD0
void PerformUseObjectMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&actorId);
    input->ReadUInt32(&targetId);
    input->ReadInt32(&actionType);
}
