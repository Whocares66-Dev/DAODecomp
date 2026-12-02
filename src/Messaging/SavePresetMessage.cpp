#include "SavePresetMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SavePresetMessage::s_classInfo = {-1, 0};
unsigned int SavePresetMessage::GetType::s_guard;

// From src/Messaging/0x007AC160_SavePresetMessage_GetType.cpp
// FUNCTION: 0x007AC160
void *SavePresetMessage::GetType()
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

// From src/Messaging/0x007AC1A0_SavePresetMessage_InitType.cpp
// FUNCTION: 0x007AC1A0
void SavePresetMessage::InitType()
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

// From src/Messaging/0x007AC560_SavePresetMessage_Create.cpp
// FUNCTION: 0x007AC560
void *SavePresetMessage::Create()
{
    return new SavePresetMessage();
}

// From src/Messaging/0x007AC920_SavePresetMessage_Clone.cpp
// FUNCTION: 0x007AC920
void *SavePresetMessage::Clone()
{
    return new SavePresetMessage(*this);
}

// From src/Messaging/0x007AC990_SavePresetMessage_GetName.cpp
// FUNCTION: 0x007AC990
void *SavePresetMessage::GetName()
{
    static ECBase::ECString s_name(L"SavePresetMessage");
    return &s_name;
}
