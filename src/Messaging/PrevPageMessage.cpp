#include "PrevPageMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PrevPageMessage::s_classInfo = {-1, 0};
unsigned int PrevPageMessage::GetType::s_guard;

// From src/Messaging/0x00771AE0_PrevPageMessage_GetType.cpp
// FUNCTION: 0x00771AE0
void *PrevPageMessage::GetType()
{
    if ((PrevPageMessage::GetType::s_guard & 1) == 0)
    {
        PrevPageMessage::GetType::s_guard = PrevPageMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771B20_PrevPageMessage_InitType.cpp
// FUNCTION: 0x00771B20
void PrevPageMessage::InitType()
{
    if ((PrevPageMessage::GetType::s_guard & 1) == 0)
    {
        PrevPageMessage::GetType::s_guard = PrevPageMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00779410_PrevPageMessage_Create.cpp
// FUNCTION: 0x00779410
void *PrevPageMessage::Create()
{
    return new PrevPageMessage();
}

// From src/Messaging/0x0077A250_PrevPageMessage_Clone.cpp
// FUNCTION: 0x0077A250
void *PrevPageMessage::Clone()
{
    return new PrevPageMessage(*this);
}

// From src/Messaging/0x0077A2C0_PrevPageMessage_GetName.cpp
// FUNCTION: 0x0077A2C0
void *PrevPageMessage::GetName()
{
    static ECBase::ECString s_name(L"PrevPageMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PrevPageMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PrevPageMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PrevPageMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PrevPageMessage::vf20(int,int,int,int)
{}
