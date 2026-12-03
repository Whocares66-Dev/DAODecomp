#include "GUICursorLeftButtonDblClickMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUICursorLeftButtonDblClickMessage::s_classInfo = {-1, 0};
unsigned int GUICursorLeftButtonDblClickMessage::GetType::s_guard;

// From src/Messaging/0x00771CC0_GUICursorLeftButtonDblClickMessage_GetType.cpp
// FUNCTION: 0x00771CC0
void *GUICursorLeftButtonDblClickMessage::GetType()
{
    if ((GUICursorLeftButtonDblClickMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorLeftButtonDblClickMessage::GetType::s_guard = GUICursorLeftButtonDblClickMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771D00_GUICursorLeftButtonDblClickMessage_InitType.cpp
// FUNCTION: 0x00771D00
void GUICursorLeftButtonDblClickMessage::InitType()
{
    if ((GUICursorLeftButtonDblClickMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorLeftButtonDblClickMessage::GetType::s_guard = GUICursorLeftButtonDblClickMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00776F20_GUICursorLeftButtonDblClickMessage_Create.cpp
// FUNCTION: 0x00776F20
Messages::Message *GUICursorLeftButtonDblClickMessage::Create()
{
    return new GUICursorLeftButtonDblClickMessage();
}

// From src/Messaging/0x0077A4F0_GUICursorLeftButtonDblClickMessage_Clone.cpp
// FUNCTION: 0x0077A4F0
void *GUICursorLeftButtonDblClickMessage::Clone()
{
    return new GUICursorLeftButtonDblClickMessage(*this);
}

// From src/Messaging/0x0077A560_GUICursorLeftButtonDblClickMessage_GetName.cpp
// FUNCTION: 0x0077A560
void *GUICursorLeftButtonDblClickMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorLeftButtonDblClickMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorLeftButtonDblClickMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorLeftButtonDblClickMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorLeftButtonDblClickMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorLeftButtonDblClickMessage::vf20(int,int,int,int)
{}
