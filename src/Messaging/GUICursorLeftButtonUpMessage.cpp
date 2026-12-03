#include "GUICursorLeftButtonUpMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUICursorLeftButtonUpMessage::s_classInfo = {-1, 0};
unsigned int GUICursorLeftButtonUpMessage::GetType::s_guard;

// From src/Messaging/0x00771C20_GUICursorLeftButtonUpMessage_GetType.cpp
// FUNCTION: 0x00771C20
void *GUICursorLeftButtonUpMessage::GetType()
{
    if ((GUICursorLeftButtonUpMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorLeftButtonUpMessage::GetType::s_guard = GUICursorLeftButtonUpMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771C60_GUICursorLeftButtonUpMessage_InitType.cpp
// FUNCTION: 0x00771C60
void GUICursorLeftButtonUpMessage::InitType()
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

// From src/Messaging/0x00776EC0_GUICursorLeftButtonUpMessage_Create.cpp
// FUNCTION: 0x00776EC0
Messages::Message *GUICursorLeftButtonUpMessage::Create()
{
    return new GUICursorLeftButtonUpMessage();
}

// From src/Messaging/0x0077A410_GUICursorLeftButtonUpMessage_Clone.cpp
// FUNCTION: 0x0077A410
void *GUICursorLeftButtonUpMessage::Clone()
{
    return new GUICursorLeftButtonUpMessage(*this);
}

// From src/Messaging/0x0077A480_GUICursorLeftButtonUpMessage_GetName.cpp
// FUNCTION: 0x0077A480
void *GUICursorLeftButtonUpMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorLeftButtonUpMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorLeftButtonUpMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorLeftButtonUpMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorLeftButtonUpMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorLeftButtonUpMessage::vf20(int,int,int,int)
{}
