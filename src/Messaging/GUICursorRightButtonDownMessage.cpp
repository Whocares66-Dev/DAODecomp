#include "GUICursorRightButtonDownMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUICursorRightButtonDownMessage::s_classInfo = {-1, 0};
unsigned int GUICursorRightButtonDownMessage::GetType::s_guard;

// From src/Messaging/0x00771F40_GUICursorRightButtonDownMessage_GetType.cpp
// FUNCTION: 0x00771F40
void *GUICursorRightButtonDownMessage::GetType()
{
    if ((GUICursorRightButtonDownMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorRightButtonDownMessage::GetType::s_guard = GUICursorRightButtonDownMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771F80_GUICursorRightButtonDownMessage_InitType.cpp
// FUNCTION: 0x00771F80
void GUICursorRightButtonDownMessage::InitType()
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

// From src/Messaging/0x007770A0_GUICursorRightButtonDownMessage_Create.cpp
// FUNCTION: 0x007770A0
void *GUICursorRightButtonDownMessage::Create()
{
    return new GUICursorRightButtonDownMessage();
}

// From src/Messaging/0x0077A870_GUICursorRightButtonDownMessage_Clone.cpp
// FUNCTION: 0x0077A870
void *GUICursorRightButtonDownMessage::Clone()
{
    return new GUICursorRightButtonDownMessage(*this);
}

// From src/Messaging/0x0077A8E0_GUICursorRightButtonDownMessage_GetName.cpp
// FUNCTION: 0x0077A8E0
void *GUICursorRightButtonDownMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorRightButtonDownMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorRightButtonDownMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorRightButtonDownMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorRightButtonDownMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorRightButtonDownMessage::vf20(int,int,int,int)
{}
