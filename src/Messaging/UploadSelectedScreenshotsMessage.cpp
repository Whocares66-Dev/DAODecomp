#include "PCH/GUIPCH.h"
#include "UploadSelectedScreenshotsMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo UploadSelectedScreenshotsMessage::s_classInfo = {-1, 0};
unsigned int UploadSelectedScreenshotsMessage::GetType::s_guard;

// From src/Messaging/0x00621550_UploadSelectedScreenshotsMessage_GetType.cpp
// FUNCTION: 0x00621550
void *UploadSelectedScreenshotsMessage::GetType()
{
    if ((UploadSelectedScreenshotsMessage::GetType::s_guard & 1) == 0)
    {
        UploadSelectedScreenshotsMessage::GetType::s_guard = UploadSelectedScreenshotsMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00621580_UploadSelectedScreenshotsMessage_Clone.cpp
// FUNCTION: 0x00621580
void *UploadSelectedScreenshotsMessage::Clone()
{
    return new UploadSelectedScreenshotsMessage(*this);
}

// From src/Messaging/0x006215F0_UploadSelectedScreenshotsMessage_InitType.cpp
// FUNCTION: 0x006215F0
void UploadSelectedScreenshotsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621610_UploadSelectedScreenshotsMessage_GetName.cpp
// FUNCTION: 0x00621610
void *UploadSelectedScreenshotsMessage::GetName()
{
    static ECBase::ECString s_name(L"UploadSelectedScreenshotsMessage");
    return &s_name;
}
