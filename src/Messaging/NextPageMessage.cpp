#include "NextPageMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo NextPageMessage::s_classInfo = {-1, 0};
unsigned int NextPageMessage::GetType::s_guard;

// From src/Messaging/0x00771A40_NextPageMessage_GetType.cpp
// FUNCTION: 0x00771A40
void *NextPageMessage::GetType()
{
    if ((NextPageMessage::GetType::s_guard & 1) == 0)
    {
        NextPageMessage::GetType::s_guard = NextPageMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771A80_NextPageMessage_InitType.cpp
// FUNCTION: 0x00771A80
void NextPageMessage::InitType()
{
    if ((NextPageMessage::GetType::s_guard & 1) == 0)
    {
        NextPageMessage::GetType::s_guard = NextPageMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007793B0_NextPageMessage_Create.cpp
// FUNCTION: 0x007793B0
Messages::Message *NextPageMessage::Create()
{
    return new NextPageMessage();
}

// From src/Messaging/0x0077A170_NextPageMessage_Clone.cpp
// FUNCTION: 0x0077A170
void *NextPageMessage::Clone()
{
    return new NextPageMessage(*this);
}

// From src/Messaging/0x0077A1E0_NextPageMessage_GetName.cpp
// FUNCTION: 0x0077A1E0
void *NextPageMessage::GetName()
{
    static ECBase::ECString s_name(L"NextPageMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void NextPageMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void NextPageMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void NextPageMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void NextPageMessage::vf20(int,int,int,int)
{}
