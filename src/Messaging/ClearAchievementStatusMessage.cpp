#include "ClearAchievementStatusMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ClearAchievementStatusMessage::s_classInfo = {-1, 0};
unsigned int ClearAchievementStatusMessage::GetType::s_guard;

// From src/Messaging/0x00620AB0_ClearAchievementStatusMessage_Create.cpp
// FUNCTION: 0x00620AB0
void *ClearAchievementStatusMessage::Create()
{
    return new ClearAchievementStatusMessage();
}

// From src/Messaging/0x00621190_ClearAchievementStatusMessage_GetType.cpp
// FUNCTION: 0x00621190
void *ClearAchievementStatusMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006211C0_ClearAchievementStatusMessage_Clone.cpp
// FUNCTION: 0x006211C0
void *ClearAchievementStatusMessage::Clone()
{
    return new ClearAchievementStatusMessage(*this);
}

// From src/Messaging/0x00621230_ClearAchievementStatusMessage_InitType.cpp
// FUNCTION: 0x00621230
void ClearAchievementStatusMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621250_ClearAchievementStatusMessage_GetName.cpp
// FUNCTION: 0x00621250
void *ClearAchievementStatusMessage::GetName()
{
    static ECBase::ECString s_name(L"ClearAchievementStatusMessage");
    return &s_name;
}
