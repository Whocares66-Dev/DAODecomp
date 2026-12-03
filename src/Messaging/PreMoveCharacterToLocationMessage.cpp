#include "PreMoveCharacterToLocationMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PreMoveCharacterToLocationMessage::s_classInfo = {-1, 0};
unsigned int PreMoveCharacterToLocationMessage::GetType::s_guard;

// From src/Messaging/0x00771720_PreMoveCharacterToLocationMessage_GetType.cpp
// FUNCTION: 0x00771720
void *PreMoveCharacterToLocationMessage::GetType()
{
    if ((PreMoveCharacterToLocationMessage::GetType::s_guard & 1) == 0)
    {
        PreMoveCharacterToLocationMessage::GetType::s_guard = PreMoveCharacterToLocationMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771760_PreMoveCharacterToLocationMessage_InitType.cpp
// FUNCTION: 0x00771760
void PreMoveCharacterToLocationMessage::InitType()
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

// From src/Messaging/0x00776C00_PreMoveCharacterToLocationMessage_Create.cpp
// FUNCTION: 0x00776C00
Messages::Message *PreMoveCharacterToLocationMessage::Create()
{
    return new PreMoveCharacterToLocationMessage();
}

// From src/Messaging/0x00779D10_PreMoveCharacterToLocationMessage_Clone.cpp
// FUNCTION: 0x00779D10
void *PreMoveCharacterToLocationMessage::Clone()
{
    return new PreMoveCharacterToLocationMessage(*this);
}

// From src/Messaging/0x00779D80_PreMoveCharacterToLocationMessage_GetName.cpp
// FUNCTION: 0x00779D80
void *PreMoveCharacterToLocationMessage::GetName()
{
    static ECBase::ECString s_name(L"PreMoveCharacterToLocationMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PreMoveCharacterToLocationMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PreMoveCharacterToLocationMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PreMoveCharacterToLocationMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PreMoveCharacterToLocationMessage::vf20(int,int,int,int)
{}
