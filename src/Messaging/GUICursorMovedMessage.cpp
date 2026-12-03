#include "GUICursorMovedMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUICursorMovedMessage::s_classInfo = {-1, 0};
unsigned int GUICursorMovedMessage::GetType::s_guard;

// From src/Messaging/0x00772120_GUICursorMovedMessage_GetType.cpp
// FUNCTION: 0x00772120
void *GUICursorMovedMessage::GetType()
{
    if ((GUICursorMovedMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorMovedMessage::GetType::s_guard = GUICursorMovedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772160_GUICursorMovedMessage_InitType.cpp
// FUNCTION: 0x00772160
void GUICursorMovedMessage::InitType()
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

// From src/Messaging/0x007771C0_GUICursorMovedMessage_Create.cpp
// FUNCTION: 0x007771C0
void *GUICursorMovedMessage::Create()
{
    return new GUICursorMovedMessage();
}

// From src/Messaging/0x0077AB10_GUICursorMovedMessage_Clone.cpp
// FUNCTION: 0x0077AB10
void *GUICursorMovedMessage::Clone()
{
    return new GUICursorMovedMessage(*this);
}

// From src/Messaging/0x0077AB80_GUICursorMovedMessage_GetName.cpp
// FUNCTION: 0x0077AB80
void *GUICursorMovedMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorMovedMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorMovedMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorMovedMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorMovedMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorMovedMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorMovedMessage::vf20(int,int,int,int)
{}
