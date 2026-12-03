#include "GUICursorMiddleButtonDblClickMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUICursorMiddleButtonDblClickMessage::s_classInfo = {-1, 0};
unsigned int GUICursorMiddleButtonDblClickMessage::GetType::s_guard;

// From
// src/Messaging/0x00771EA0_GUICursorMiddleButtonDblClickMessage_GetType.cpp
// FUNCTION: 0x00771EA0
void *GUICursorMiddleButtonDblClickMessage::GetType()
{
    if ((GUICursorMiddleButtonDblClickMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorMiddleButtonDblClickMessage::GetType::s_guard = GUICursorMiddleButtonDblClickMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x00771EE0_GUICursorMiddleButtonDblClickMessage_InitType.cpp
// FUNCTION: 0x00771EE0
void GUICursorMiddleButtonDblClickMessage::InitType()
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

// From src/Messaging/0x00777040_GUICursorMiddleButtonDblClickMessage_Create.cpp
// FUNCTION: 0x00777040
Messages::Message *GUICursorMiddleButtonDblClickMessage::Create()
{
    return new GUICursorMiddleButtonDblClickMessage();
}

// From src/Messaging/0x0077A790_GUICursorMiddleButtonDblClickMessage_Clone.cpp
// FUNCTION: 0x0077A790
void *GUICursorMiddleButtonDblClickMessage::Clone()
{
    return new GUICursorMiddleButtonDblClickMessage(*this);
}

// From
// src/Messaging/0x0077A800_GUICursorMiddleButtonDblClickMessage_GetName.cpp
// FUNCTION: 0x0077A800
void *GUICursorMiddleButtonDblClickMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorMiddleButtonDblClickMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorMiddleButtonDblClickMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorMiddleButtonDblClickMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorMiddleButtonDblClickMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorMiddleButtonDblClickMessage::vf20(int,int,int,int)
{}
