// The original translation unit of the object 0x0063FE90..0x0063FF40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "UserTogglePauseMessage.h"
#include "ECBase/ECString.h"

#include "ShutDownToStartMenuMessage.h"

#include "GameModeRequest.h"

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
