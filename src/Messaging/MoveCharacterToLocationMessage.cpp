#include "MoveCharacterToLocationMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo MoveCharacterToLocationMessage::s_classInfo = {-1, 0};
unsigned int MoveCharacterToLocationMessage::GetType::s_guard;

// From src/Messaging/0x007717C0_MoveCharacterToLocationMessage_GetType.cpp
// FUNCTION: 0x007717C0
void *MoveCharacterToLocationMessage::GetType()
{
    if ((MoveCharacterToLocationMessage::GetType::s_guard & 1) == 0)
    {
        MoveCharacterToLocationMessage::GetType::s_guard = MoveCharacterToLocationMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771800_MoveCharacterToLocationMessage_InitType.cpp
// FUNCTION: 0x00771800
void MoveCharacterToLocationMessage::InitType()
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

// From src/Messaging/0x00776C60_MoveCharacterToLocationMessage_Create.cpp
// FUNCTION: 0x00776C60
void *MoveCharacterToLocationMessage::Create()
{
    return new MoveCharacterToLocationMessage();
}

// From src/Messaging/0x00779DF0_MoveCharacterToLocationMessage_Clone.cpp
// FUNCTION: 0x00779DF0
void *MoveCharacterToLocationMessage::Clone()
{
    return new MoveCharacterToLocationMessage(*this);
}

// From src/Messaging/0x00779E60_MoveCharacterToLocationMessage_GetName.cpp
// FUNCTION: 0x00779E60
void *MoveCharacterToLocationMessage::GetName()
{
    static ECBase::ECString s_name(L"MoveCharacterToLocationMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void MoveCharacterToLocationMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void MoveCharacterToLocationMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void MoveCharacterToLocationMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void MoveCharacterToLocationMessage::vf20(int,int,int,int)
{}
