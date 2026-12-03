#include "GUICursorMiddleButtonUpMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUICursorMiddleButtonUpMessage::s_classInfo = {-1, 0};
unsigned int GUICursorMiddleButtonUpMessage::GetType::s_guard;

// From src/Messaging/0x00771E00_GUICursorMiddleButtonUpMessage_GetType.cpp
// FUNCTION: 0x00771E00
void *GUICursorMiddleButtonUpMessage::GetType()
{
    if ((GUICursorMiddleButtonUpMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorMiddleButtonUpMessage::GetType::s_guard = GUICursorMiddleButtonUpMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771E40_GUICursorMiddleButtonUpMessage_InitType.cpp
// FUNCTION: 0x00771E40
void GUICursorMiddleButtonUpMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00776FE0_GUICursorMiddleButtonUpMessage_Create.cpp
// FUNCTION: 0x00776FE0
void *GUICursorMiddleButtonUpMessage::Create()
{
    return new GUICursorMiddleButtonUpMessage();
}

// From src/Messaging/0x0077A6B0_GUICursorMiddleButtonUpMessage_Clone.cpp
// FUNCTION: 0x0077A6B0
void *GUICursorMiddleButtonUpMessage::Clone()
{
    return new GUICursorMiddleButtonUpMessage(*this);
}

// From src/Messaging/0x0077A720_GUICursorMiddleButtonUpMessage_GetName.cpp
// FUNCTION: 0x0077A720
void *GUICursorMiddleButtonUpMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorMiddleButtonUpMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorMiddleButtonUpMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorMiddleButtonUpMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorMiddleButtonUpMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorMiddleButtonUpMessage::vf20(int,int,int,int)
{}
