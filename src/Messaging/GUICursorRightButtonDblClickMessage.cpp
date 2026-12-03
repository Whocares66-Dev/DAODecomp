#include "GUICursorRightButtonDblClickMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUICursorRightButtonDblClickMessage::s_classInfo = {-1, 0};
unsigned int GUICursorRightButtonDblClickMessage::GetType::s_guard;

// From src/Messaging/0x00772080_GUICursorRightButtonDblClickMessage_GetType.cpp
// FUNCTION: 0x00772080
void *GUICursorRightButtonDblClickMessage::GetType()
{
    if ((GUICursorRightButtonDblClickMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorRightButtonDblClickMessage::GetType::s_guard = GUICursorRightButtonDblClickMessage::GetType::s_guard | 1;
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
// src/Messaging/0x007720C0_GUICursorRightButtonDblClickMessage_InitType.cpp
// FUNCTION: 0x007720C0
void GUICursorRightButtonDblClickMessage::InitType()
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

// From src/Messaging/0x00777160_GUICursorRightButtonDblClickMessage_Create.cpp
// FUNCTION: 0x00777160
void *GUICursorRightButtonDblClickMessage::Create()
{
    return new GUICursorRightButtonDblClickMessage();
}

// From src/Messaging/0x0077AA30_GUICursorRightButtonDblClickMessage_Clone.cpp
// FUNCTION: 0x0077AA30
void *GUICursorRightButtonDblClickMessage::Clone()
{
    return new GUICursorRightButtonDblClickMessage(*this);
}

// From src/Messaging/0x0077AAA0_GUICursorRightButtonDblClickMessage_GetName.cpp
// FUNCTION: 0x0077AAA0
void *GUICursorRightButtonDblClickMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorRightButtonDblClickMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorRightButtonDblClickMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorRightButtonDblClickMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorRightButtonDblClickMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorRightButtonDblClickMessage::vf20(int,int,int,int)
{}
