#include "LoadPresetMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo LoadPresetMessage::s_classInfo = {-1, 0};
unsigned int LoadPresetMessage::GetType::s_guard;

// From src/Messaging/0x007AC0C0_LoadPresetMessage_GetType.cpp
// FUNCTION: 0x007AC0C0
void *LoadPresetMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007AC100_LoadPresetMessage_InitType.cpp
// FUNCTION: 0x007AC100
void LoadPresetMessage::InitType()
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

// From src/Messaging/0x007AC4E0_LoadPresetMessage_Create.cpp
// FUNCTION: 0x007AC4E0
void *LoadPresetMessage::Create()
{
    return new LoadPresetMessage();
}

// From src/Messaging/0x007AC840_LoadPresetMessage_Clone.cpp
// FUNCTION: 0x007AC840
void *LoadPresetMessage::Clone()
{
    return new LoadPresetMessage(*this);
}

// From src/Messaging/0x007AC8B0_LoadPresetMessage_GetName.cpp
// FUNCTION: 0x007AC8B0
void *LoadPresetMessage::GetName()
{
    static ECBase::ECString s_name(L"LoadPresetMessage");
    return &s_name;
}
