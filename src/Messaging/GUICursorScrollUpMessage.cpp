#include "GUICursorScrollUpMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUICursorScrollUpMessage::s_classInfo = {-1, 0};
unsigned int GUICursorScrollUpMessage::GetType::s_guard;

extern "C" int atexit(void(__cdecl *func)(void));

void FUN_00AD7FC0();

// From src/Messaging/0x007721C0_GUICursorScrollUpMessage_GetType.cpp
// FUNCTION: 0x007721C0
void *GUICursorScrollUpMessage::GetType()
{
    if ((GUICursorScrollUpMessage::GetType::s_guard & 1) == 0)
    {
        GUICursorScrollUpMessage::GetType::s_guard = GUICursorScrollUpMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772200_GUICursorScrollUpMessage_InitType.cpp
// FUNCTION: 0x00772200
void GUICursorScrollUpMessage::InitType()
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

// From src/Messaging/0x00777220_GUICursorScrollUpMessage_Create.cpp
// FUNCTION: 0x00777220
Messages::Message *GUICursorScrollUpMessage::Create()
{
    return new GUICursorScrollUpMessage();
}

// From src/Messaging/0x0077ABF0_GUICursorScrollUpMessage_Clone.cpp
// FUNCTION: 0x0077ABF0
void *GUICursorScrollUpMessage::Clone()
{
    return new GUICursorScrollUpMessage(*this);
}

// From src/Messaging/0x0077AC60_GUICursorScrollUpMessage_GetName.cpp
// FUNCTION: 0x0077AC60
void *GUICursorScrollUpMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICursorScrollUpMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUICursorScrollUpMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorScrollUpMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUICursorScrollUpMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUICursorScrollUpMessage::vf20(int,int,int,int)
{}
