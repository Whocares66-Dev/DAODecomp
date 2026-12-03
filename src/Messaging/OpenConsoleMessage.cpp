#include "OpenConsoleMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo OpenConsoleMessage::s_classInfo = {-1, 0};
unsigned int OpenConsoleMessage::GetType::s_guard;

// From src/Messaging/0x00775F50_OpenConsoleMessage_GetType.cpp
// FUNCTION: 0x00775F50
void *OpenConsoleMessage::GetType()
{
    if ((OpenConsoleMessage::GetType::s_guard & 1) == 0)
    {
        OpenConsoleMessage::GetType::s_guard = OpenConsoleMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775F90_OpenConsoleMessage_InitType.cpp
// FUNCTION: 0x00775F90
void OpenConsoleMessage::InitType()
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

// From src/Messaging/0x00779A10_OpenConsoleMessage_Create.cpp
// FUNCTION: 0x00779A10
void *OpenConsoleMessage::Create()
{
    return new OpenConsoleMessage();
}

// From src/Messaging/0x00780040_OpenConsoleMessage_Clone.cpp
// FUNCTION: 0x00780040
void *OpenConsoleMessage::Clone()
{
    return new OpenConsoleMessage(*this);
}

// From src/Messaging/0x007800B0_OpenConsoleMessage_GetName.cpp
// FUNCTION: 0x007800B0
void *OpenConsoleMessage::GetName()
{
    static ECBase::ECString s_name(L"OpenConsoleMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void OpenConsoleMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void OpenConsoleMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void OpenConsoleMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void OpenConsoleMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void OpenConsoleMessage::vf20(int,int,int,int)
{}
