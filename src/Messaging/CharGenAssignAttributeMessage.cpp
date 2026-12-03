#include "CharGenAssignAttributeMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenAssignAttributeMessage::s_classInfo = {-1, 0};
unsigned int CharGenAssignAttributeMessage::GetType::s_guard;

// From src/Messaging/0x007FC1D0_CharGenAssignAttributeMessage_GetType.cpp
// FUNCTION: 0x007FC1D0
void *CharGenAssignAttributeMessage::GetType()
{
    if ((CharGenAssignAttributeMessage::GetType::s_guard & 1) == 0)
    {
        CharGenAssignAttributeMessage::GetType::s_guard = CharGenAssignAttributeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FC210_CharGenAssignAttributeMessage_InitType.cpp
// FUNCTION: 0x007FC210
void CharGenAssignAttributeMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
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

// From src/Messaging/0x007FC270_CharGenAssignAttributeMessage_GetName.cpp
// FUNCTION: 0x007FC270
void *CharGenAssignAttributeMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenAssignAttributeMessage");
    return &s_name;
}

// From src/Messaging/0x007FC920_CharGenAssignAttributeMessage_Clone.cpp
// FUNCTION: 0x007FC920
void *CharGenAssignAttributeMessage::Clone()
{
    return new CharGenAssignAttributeMessage(*this);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenAssignAttributeMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenAssignAttributeMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenAssignAttributeMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenAssignAttributeMessage::vf20(int, int, int, int)
{
}

#include "Messages/DataStream.h"

// the exe folds this body with 0x00773BD0
void CharGenAssignAttributeMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&attributeId);
    input->ReadInt32(&attributeDelta);
}
