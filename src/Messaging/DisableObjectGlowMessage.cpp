#include "DisableObjectGlowMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo DisableObjectGlowMessage::s_classInfo = {-1, 0};
unsigned int DisableObjectGlowMessage::GetType::s_guard;

// From src/Messaging/0x0070B090_DisableObjectGlowMessage_GetType.cpp
// FUNCTION: 0x0070B090
void *DisableObjectGlowMessage::GetType()
{
    if ((DisableObjectGlowMessage::GetType::s_guard & 1) == 0)
    {
        DisableObjectGlowMessage::GetType::s_guard = DisableObjectGlowMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0070B0D0_DisableObjectGlowMessage_InitType.cpp
// FUNCTION: 0x0070B0D0
void DisableObjectGlowMessage::InitType()
{
    if ((DisableObjectGlowMessage::GetType::s_guard & 1) == 0)
    {
        DisableObjectGlowMessage::GetType::s_guard = DisableObjectGlowMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0070C440_DisableObjectGlowMessage_Clone.cpp
// FUNCTION: 0x0070C440
void *DisableObjectGlowMessage::Clone()
{
    return new DisableObjectGlowMessage(*this);
}

// From src/Messaging/0x0070C4B0_DisableObjectGlowMessage_GetName.cpp
// FUNCTION: 0x0070C4B0
void *DisableObjectGlowMessage::GetName()
{
    static ECBase::ECString s_name(L"DisableObjectGlowMessage");
    return &s_name;
}

// From src/Messaging/0x00779540_DisableObjectGlowMessage_Create.cpp
// FUNCTION: 0x00779540
Messages::Message *DisableObjectGlowMessage::Create()
{
    return new DisableObjectGlowMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisableObjectGlowMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisableObjectGlowMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisableObjectGlowMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisableObjectGlowMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DisableObjectGlowMessage::vf20(int,int,int,int)
{}
