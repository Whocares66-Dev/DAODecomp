#include "PCH/GUIPCH.h"
#include "ClearAchievementStatusMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ClearAchievementStatusMessage::s_classInfo = {-1, 0};
unsigned int ClearAchievementStatusMessage::GetType::s_guard;

// From src/Messaging/0x00621190_ClearAchievementStatusMessage_GetType.cpp
// FUNCTION: 0x00621190
void *ClearAchievementStatusMessage::GetType()
{
    if ((ClearAchievementStatusMessage::GetType::s_guard & 1) == 0)
    {
        ClearAchievementStatusMessage::GetType::s_guard = ClearAchievementStatusMessage::GetType::s_guard | 1;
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

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void ClearAchievementStatusMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&achievementIndex);
}
