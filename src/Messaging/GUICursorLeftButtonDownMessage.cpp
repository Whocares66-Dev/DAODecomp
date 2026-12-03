#include "GUICursorLeftButtonDownMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUICursorLeftButtonDownMessage::s_classInfo = {-1, 0};
unsigned int GUICursorLeftButtonDownMessage::GetType::s_guard;

// From src/Messaging/0x00771B80_GUICursorLeftButtonDownMessage_GetType.cpp
// FUNCTION: 0x00771B80
void *GUICursorLeftButtonDownMessage::GetType()
{
    if ((GUICursorLeftButtonDownMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorLeftButtonDownMessage::GetType::s_guard = GUICursorLeftButtonDownMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771BC0_GUICursorLeftButtonDownMessage_InitType.cpp
// FUNCTION: 0x00771BC0
void GUICursorLeftButtonDownMessage::InitType()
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

// From src/Messaging/0x00776E60_GUICursorLeftButtonDownMessage_Create.cpp
// FUNCTION: 0x00776E60
void *GUICursorLeftButtonDownMessage::Create()
{
    return new GUICursorLeftButtonDownMessage();
}

// From src/Messaging/0x0077A330_GUICursorLeftButtonDownMessage_Clone.cpp
// FUNCTION: 0x0077A330
void *GUICursorLeftButtonDownMessage::Clone()
{
    return new GUICursorLeftButtonDownMessage(*this);
}

// From src/Messaging/0x0077A3A0_GUICursorLeftButtonDownMessage_GetName.cpp
// FUNCTION: 0x0077A3A0
void *GUICursorLeftButtonDownMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorLeftButtonDownMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorLeftButtonDownMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorLeftButtonDownMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorLeftButtonDownMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorLeftButtonDownMessage::vf20(int,int,int,int)
{}
