#include "PCH/GUIPCH.h"
#include "RetrieveAchievementInfoMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RetrieveAchievementInfoMessage::s_classInfo = {-1, 0};
unsigned int RetrieveAchievementInfoMessage::GetType::s_guard;

// From src/Messaging/0x00621060_RetrieveAchievementInfoMessage_GetType.cpp
// FUNCTION: 0x00621060
void *RetrieveAchievementInfoMessage::GetType()
{
    if ((RetrieveAchievementInfoMessage::GetType::s_guard & 1) == 0)
    {
        RetrieveAchievementInfoMessage::GetType::s_guard = RetrieveAchievementInfoMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00621090_RetrieveAchievementInfoMessage_Clone.cpp
// FUNCTION: 0x00621090
void *RetrieveAchievementInfoMessage::Clone()
{
    return new RetrieveAchievementInfoMessage(*this);
}

// From src/Messaging/0x00621100_RetrieveAchievementInfoMessage_InitType.cpp
// FUNCTION: 0x00621100
void RetrieveAchievementInfoMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621120_RetrieveAchievementInfoMessage_GetName.cpp
// FUNCTION: 0x00621120
void *RetrieveAchievementInfoMessage::GetName()
{
    static ECBase::ECString s_name(L"RetrieveAchievementInfoMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void RetrieveAchievementInfoMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&achievementIndex);
}
