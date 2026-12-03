#include "GUICursorRightButtonUpMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUICursorRightButtonUpMessage::s_classInfo = {-1, 0};
unsigned int GUICursorRightButtonUpMessage::GetType::s_guard;

// From src/Messaging/0x00771FE0_GUICursorRightButtonUpMessage_GetType.cpp
// FUNCTION: 0x00771FE0
void *GUICursorRightButtonUpMessage::GetType()
{
    if ((GUICursorRightButtonUpMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorRightButtonUpMessage::GetType::s_guard = GUICursorRightButtonUpMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772020_GUICursorRightButtonUpMessage_InitType.cpp
// FUNCTION: 0x00772020
void GUICursorRightButtonUpMessage::InitType()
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

// From src/Messaging/0x00777100_GUICursorRightButtonUpMessage_Create.cpp
// FUNCTION: 0x00777100
void *GUICursorRightButtonUpMessage::Create()
{
    return new GUICursorRightButtonUpMessage();
}

// From src/Messaging/0x0077A950_GUICursorRightButtonUpMessage_Clone.cpp
// FUNCTION: 0x0077A950
void *GUICursorRightButtonUpMessage::Clone()
{
    return new GUICursorRightButtonUpMessage(*this);
}

// From src/Messaging/0x0077A9C0_GUICursorRightButtonUpMessage_GetName.cpp
// FUNCTION: 0x0077A9C0
void *GUICursorRightButtonUpMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorRightButtonUpMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorRightButtonUpMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorRightButtonUpMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorRightButtonUpMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorRightButtonUpMessage::vf20(int,int,int,int)
{}
