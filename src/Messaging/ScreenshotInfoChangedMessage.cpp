#include "ScreenshotInfoChangedMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ScreenshotInfoChangedMessage::s_classInfo = {-1, 0};
unsigned int ScreenshotInfoChangedMessage::GetType::s_guard;

// From src/Messaging/0x00620D30_ScreenshotInfoChangedMessage_Create.cpp
// FUNCTION: 0x00620D30
void *ScreenshotInfoChangedMessage::Create()
{
    return new ScreenshotInfoChangedMessage();
}

// From src/Messaging/0x006218E0_ScreenshotInfoChangedMessage_GetType.cpp
// FUNCTION: 0x006218E0
void *ScreenshotInfoChangedMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00621910_ScreenshotInfoChangedMessage_Clone.cpp
// FUNCTION: 0x00621910
void *ScreenshotInfoChangedMessage::Clone()
{
    return new ScreenshotInfoChangedMessage(*this);
}

// From src/Messaging/0x00621980_ScreenshotInfoChangedMessage_InitType.cpp
// FUNCTION: 0x00621980
void ScreenshotInfoChangedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x006219A0_ScreenshotInfoChangedMessage_GetName.cpp
// FUNCTION: 0x006219A0
void *ScreenshotInfoChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"ScreenshotInfoChangedMessage");
    return &s_name;
}
