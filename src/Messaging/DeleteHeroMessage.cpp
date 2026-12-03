#include "DeleteHeroMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo DeleteHeroMessage::s_classInfo = {-1, 0};
unsigned int DeleteHeroMessage::GetType::s_guard;

// From src/Messaging/0x00773450_DeleteHeroMessage_GetType.cpp
// FUNCTION: 0x00773450
void *DeleteHeroMessage::GetType()
{
    if ((DeleteHeroMessage::GetType::s_guard & 1) == 0)
    {
        DeleteHeroMessage::GetType::s_guard = DeleteHeroMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773490_DeleteHeroMessage_InitType.cpp
// FUNCTION: 0x00773490
void DeleteHeroMessage::InitType()
{
    if ((DeleteHeroMessage::GetType::s_guard & 1) == 0)
    {
        DeleteHeroMessage::GetType::s_guard = DeleteHeroMessage::GetType::s_guard | 1;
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

// FUNCTION: 0x00775B90
void DeleteHeroMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&field_0x4);
}

// From src/Messaging/0x00777F40_DeleteHeroMessage_Create.cpp
// FUNCTION: 0x00777F40
void *DeleteHeroMessage::Create(void)
{
    return new DeleteHeroMessage();
}

// From src/Messaging/0x0077C560_DeleteHeroMessage_Clone.cpp
// FUNCTION: 0x0077C560
void *DeleteHeroMessage::Clone()
{
    return new DeleteHeroMessage(*this);
}

// From src/Messaging/0x0077C5D0_DeleteHeroMessage_GetName.cpp
// FUNCTION: 0x0077C5D0
void *DeleteHeroMessage::GetName()
{
    static ECBase::ECString s_name(L"DeleteHeroMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DeleteHeroMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DeleteHeroMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DeleteHeroMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DeleteHeroMessage::vf20(int,int,int,int)
{}
