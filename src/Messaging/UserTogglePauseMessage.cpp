// The original translation unit of the object 0x0063FE90..0x0077E260 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "UserTogglePauseMessage.h"
#include "ECBase/ECString.h"
#include "ShutDownToStartMenuMessage.h"
#include "GameModeRequest.h"
#include "RefreshCreditEntriesMessage.h"
#include "ShowCreditsMessage.h"

Messages::ClassInfo UserTogglePauseMessage::s_classInfo = {-1, 0};

unsigned int UserTogglePauseMessage::GetType::s_guard;

// From src/Messaging/0x0063FE90_UserTogglePauseMessage_GetType.cpp
// FUNCTION: 0x0063FE90
void *UserTogglePauseMessage::GetType()
{
    if ((UserTogglePauseMessage::GetType::s_guard & 1) == 0)
    {
        UserTogglePauseMessage::GetType::s_guard = UserTogglePauseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0063FED0_ShutDownToStartMenuMessage_GetType.cpp
// FUNCTION: 0x0063FED0
void *ShutDownToStartMenuMessage::GetType()
{
    if ((ShutDownToStartMenuMessage::GetType::s_guard & 1) == 0)
    {
        ShutDownToStartMenuMessage::GetType::s_guard = ShutDownToStartMenuMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GameModes/0x0063FF10_GameModeRequest_FreeData.cpp
// FUNCTION: 0x0063FF10
void GameModeRequest::FreeData()
{
    if (data)
    {
        data->FreeContents();
        if (data)
        {
            delete data;
            data = 0;
        }
    }
}

// From src/Messaging/0x007748A0_UserTogglePauseMessage_InitType.cpp
// FUNCTION: 0x007748A0
void UserTogglePauseMessage::InitType()
{
    if ((UserTogglePauseMessage::GetType::s_guard & 1) == 0)
    {
        UserTogglePauseMessage::GetType::s_guard = UserTogglePauseMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00774900_RefreshCreditEntriesMessage_InitType.cpp
// FUNCTION: 0x00774900
void RefreshCreditEntriesMessage::InitType()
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

// From src/Messaging/0x00774960_ShowCreditsMessage_InitType.cpp
// FUNCTION: 0x00774960
void ShowCreditsMessage::InitType()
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

// From src/Messaging/0x0077E180_UserTogglePauseMessage_Clone.cpp
// FUNCTION: 0x0077E180
void *UserTogglePauseMessage::Clone()
{
    return new UserTogglePauseMessage(*this);
}

// From src/Messaging/0x0077E1F0_UserTogglePauseMessage_GetName.cpp
// FUNCTION: 0x0077E1F0
void *UserTogglePauseMessage::GetName()
{
    static ECBase::ECString s_name(L"UserTogglePauseMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void UserTogglePauseMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void UserTogglePauseMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UserTogglePauseMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UserTogglePauseMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void UserTogglePauseMessage::vf20(int, int, int, int)
{
}
