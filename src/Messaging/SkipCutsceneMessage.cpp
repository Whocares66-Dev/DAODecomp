#include "SkipCutsceneMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SkipCutsceneMessage::s_classInfo = {-1, 0};
unsigned int SkipCutsceneMessage::GetType::s_guard;

// From src/Messaging/0x00775290_SkipCutsceneMessage_GetType.cpp
// FUNCTION: 0x00775290
void *SkipCutsceneMessage::GetType()
{
    if ((SkipCutsceneMessage::GetType::s_guard & 1) == 0)
    {
        SkipCutsceneMessage::GetType::s_guard = SkipCutsceneMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007752D0_SkipCutsceneMessage_InitType.cpp
// FUNCTION: 0x007752D0
void SkipCutsceneMessage::InitType()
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

// From src/Messaging/0x00778E20_SkipCutsceneMessage_Create.cpp
// FUNCTION: 0x00778E20
Messages::Message *SkipCutsceneMessage::Create()
{
    return new SkipCutsceneMessage();
}

// From src/Messaging/0x0077EF80_SkipCutsceneMessage_Clone.cpp
// FUNCTION: 0x0077EF80
void *SkipCutsceneMessage::Clone()
{
    return new SkipCutsceneMessage(*this);
}

// From src/Messaging/0x0077EFF0_SkipCutsceneMessage_GetName.cpp
// FUNCTION: 0x0077EFF0
void *SkipCutsceneMessage::GetName()
{
    static ECBase::ECString s_name(L"SkipCutsceneMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SkipCutsceneMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SkipCutsceneMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SkipCutsceneMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SkipCutsceneMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SkipCutsceneMessage::vf20(int,int,int,int)
{}
