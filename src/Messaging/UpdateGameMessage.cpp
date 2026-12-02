#include "UpdateGameMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo UpdateGameMessage::s_classInfo = {-1, 0};
unsigned int UpdateGameMessage::GetType::s_guard;

int __cdecl atexit(void(__cdecl *func)(void));

// From src/Messaging/0x004B2840_UpdateGameMessage_GetType.cpp
// FUNCTION: 0x004B2840
void *UpdateGameMessage::GetType()
{
    if ((UpdateGameMessage::GetType::s_guard & 1) == 0)
    {
        UpdateGameMessage::GetType::s_guard |= 1;
        UpdateGameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &UpdateGameMessage::s_classInfo;
}

// From src/Messaging/0x004B2870_UpdateGameMessage_InitType.cpp
// FUNCTION: 0x004B2870
void UpdateGameMessage::InitType()
{
    if ((UpdateGameMessage::GetType::s_guard & 1) == 0)
    {
        UpdateGameMessage::GetType::s_guard |= 1;
        UpdateGameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x004B32A0_UpdateGameMessage_Create.cpp
// FUNCTION: 0x004B32A0
void *UpdateGameMessage::Create()
{
    return new UpdateGameMessage;
}

// From src/Messaging/0x004B3B10_UpdateGameMessage_Clone.cpp
// FUNCTION: 0x004B3B10
void *UpdateGameMessage::Clone()
{
    return new UpdateGameMessage(*this);
}

// From src/Messaging/0x004B3B80_UpdateGameMessage_GetName.cpp
// FUNCTION: 0x004B3B80
void *UpdateGameMessage::GetName()
{
    static ECBase::ECString s_name(L"UpdateGameMessage");
    return &s_name;
}
