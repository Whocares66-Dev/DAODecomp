#include "IsValidTargetMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo IsValidTargetMessage::s_classInfo = {-1, 0};
unsigned int IsValidTargetMessage::GetType::s_guard;

// From src/Messaging/0x00772760_IsValidTargetMessage_GetType.cpp
// FUNCTION: 0x00772760
void *IsValidTargetMessage::GetType()
{
    if ((IsValidTargetMessage::GetType::s_guard & 1) == 0)
    {
        IsValidTargetMessage::GetType::s_guard = IsValidTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007727A0_IsValidTargetMessage_InitType.cpp
// FUNCTION: 0x007727A0
void IsValidTargetMessage::InitType()
{
    if ((IsValidTargetMessage::GetType::s_guard & 1) == 0)
    {
        IsValidTargetMessage::GetType::s_guard = IsValidTargetMessage::GetType::s_guard | 1;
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

// FUNCTION: 0x00774030
void IsValidTargetMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadBool(&isValidTarget);
}

// From src/Messaging/0x007775E0_IsValidTargetMessage_Create.cpp
// FUNCTION: 0x007775E0
void *IsValidTargetMessage::Create()
{
    return new IsValidTargetMessage();
}

// From src/Messaging/0x0077B3E0_IsValidTargetMessage_Clone.cpp
// FUNCTION: 0x0077B3E0
void *IsValidTargetMessage::Clone()
{
    return new IsValidTargetMessage(*this);
}

// From src/Messaging/0x0077B450_IsValidTargetMessage_GetName.cpp
// FUNCTION: 0x0077B450
void *IsValidTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"IsValidTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void IsValidTargetMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void IsValidTargetMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void IsValidTargetMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void IsValidTargetMessage::vf20(int,int,int,int)
{}
