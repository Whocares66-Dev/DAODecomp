#include "RetrieveAchievementListMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RetrieveAchievementListMessage::s_classInfo = {-1, 0};
unsigned int RetrieveAchievementListMessage::GetType::s_guard;

// From src/Messaging/0x006209D0_RetrieveAchievementListMessage_Create.cpp
// FUNCTION: 0x006209D0
Messages::Message *RetrieveAchievementListMessage::Create()
{
    return new RetrieveAchievementListMessage();
}

// From src/Messaging/0x00620F30_RetrieveAchievementListMessage_GetType.cpp
// FUNCTION: 0x00620F30
void *RetrieveAchievementListMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00620F60_RetrieveAchievementListMessage_Clone.cpp
// FUNCTION: 0x00620F60
void *RetrieveAchievementListMessage::Clone()
{
    return new RetrieveAchievementListMessage(*this);
}

// From src/Messaging/0x00620FD0_RetrieveAchievementListMessage_InitType.cpp
// FUNCTION: 0x00620FD0
void RetrieveAchievementListMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00620FF0_RetrieveAchievementListMessage_GetName.cpp
// FUNCTION: 0x00620FF0
void *RetrieveAchievementListMessage::GetName()
{
    static unsigned int s_guard;
    static ECBase::ECString s_name(L"RetrieveAchievementListMessage");
    return &s_name;
}
