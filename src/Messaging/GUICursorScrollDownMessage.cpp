#include "GUICursorScrollDownMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUICursorScrollDownMessage::s_classInfo = {-1, 0};
unsigned int GUICursorScrollDownMessage::GetType::s_guard;

// From src/Messaging/0x00772260_GUICursorScrollDownMessage_GetType.cpp
// FUNCTION: 0x00772260
void *GUICursorScrollDownMessage::GetType()
{
    if ((GUICursorScrollDownMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorScrollDownMessage::GetType::s_guard = GUICursorScrollDownMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007722A0_GUICursorScrollDownMessage_InitType.cpp
// FUNCTION: 0x007722A0
void GUICursorScrollDownMessage::InitType()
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

// From src/Messaging/0x00777280_GUICursorScrollDownMessage_Create.cpp
// FUNCTION: 0x00777280
void *GUICursorScrollDownMessage::Create()
{
    return new GUICursorScrollDownMessage();
}

// From src/Messaging/0x0077ACD0_GUICursorScrollDownMessage_Clone.cpp
// FUNCTION: 0x0077ACD0
void *GUICursorScrollDownMessage::Clone()
{
    return new GUICursorScrollDownMessage(*this);
}

// From src/Messaging/0x0077AD40_GUICursorScrollDownMessage_GetName.cpp
// FUNCTION: 0x0077AD40
void *GUICursorScrollDownMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorScrollDownMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorScrollDownMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorScrollDownMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorScrollDownMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorScrollDownMessage::vf20(int,int,int,int)
{}
