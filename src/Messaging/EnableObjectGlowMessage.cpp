#include "EnableObjectGlowMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo EnableObjectGlowMessage::s_classInfo = {-1, 0};
unsigned int EnableObjectGlowMessage::GetType::s_guard;

// From src/Messaging/0x0070AFF0_EnableObjectGlowMessage_GetType.cpp
// FUNCTION: 0x0070AFF0
void *EnableObjectGlowMessage::GetType()
{
    if ((EnableObjectGlowMessage::GetType::s_guard & 1) == 0)
    {
        EnableObjectGlowMessage::GetType::s_guard = EnableObjectGlowMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0070B030_EnableObjectGlowMessage_InitType.cpp
// FUNCTION: 0x0070B030
void EnableObjectGlowMessage::InitType()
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

// From src/Messaging/0x0070C360_EnableObjectGlowMessage_Clone.cpp
// FUNCTION: 0x0070C360
void *EnableObjectGlowMessage::Clone()
{
    return new EnableObjectGlowMessage(*this);
}

// From src/Messaging/0x0070C3D0_EnableObjectGlowMessage_GetName.cpp
// FUNCTION: 0x0070C3D0
void *EnableObjectGlowMessage::GetName()
{
    static ECBase::ECString s_name(L"EnableObjectGlowMessage");
    return &s_name;
}

// From src/Messaging/0x007794E0_EnableObjectGlowMessage_Create.cpp
// FUNCTION: 0x007794E0
Messages::Message *EnableObjectGlowMessage::Create()
{
    return new EnableObjectGlowMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EnableObjectGlowMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EnableObjectGlowMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void EnableObjectGlowMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void EnableObjectGlowMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void EnableObjectGlowMessage::vf20(int,int,int,int)
{}
