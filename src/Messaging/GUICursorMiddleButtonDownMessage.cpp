#include "GUICursorMiddleButtonDownMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUICursorMiddleButtonDownMessage::s_classInfo = {-1, 0};
unsigned int GUICursorMiddleButtonDownMessage::GetType::s_guard;

// From src/Messaging/0x00771D60_GUICursorMiddleButtonDownMessage_GetType.cpp
// FUNCTION: 0x00771D60
void *GUICursorMiddleButtonDownMessage::GetType()
{
    if ((GUICursorMiddleButtonDownMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorMiddleButtonDownMessage::GetType::s_guard = GUICursorMiddleButtonDownMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771DA0_GUICursorMiddleButtonDownMessage_InitType.cpp
// FUNCTION: 0x00771DA0
void GUICursorMiddleButtonDownMessage::InitType()
{
    if ((GUICursorMiddleButtonDownMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorMiddleButtonDownMessage::GetType::s_guard = GUICursorMiddleButtonDownMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00776F80_GUICursorMiddleButtonDownMessage_Create.cpp
// FUNCTION: 0x00776F80
Messages::Message *GUICursorMiddleButtonDownMessage::Create()
{
    return new GUICursorMiddleButtonDownMessage();
}

// From src/Messaging/0x0077A5D0_GUICursorMiddleButtonDownMessage_Clone.cpp
// FUNCTION: 0x0077A5D0
void *GUICursorMiddleButtonDownMessage::Clone()
{
    return new GUICursorMiddleButtonDownMessage(*this);
}

// From src/Messaging/0x0077A640_GUICursorMiddleButtonDownMessage_GetName.cpp
// FUNCTION: 0x0077A640
void *GUICursorMiddleButtonDownMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorMiddleButtonDownMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorMiddleButtonDownMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorMiddleButtonDownMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorMiddleButtonDownMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorMiddleButtonDownMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorMiddleButtonDownMessage::vf20(int,int,int,int)
{}
