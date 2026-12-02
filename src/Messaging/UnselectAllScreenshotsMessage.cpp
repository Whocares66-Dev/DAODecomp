#include "UnselectAllScreenshotsMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo UnselectAllScreenshotsMessage::s_classInfo = {-1, 0};
unsigned int UnselectAllScreenshotsMessage::GetType::s_guard;

// From src/Messaging/0x00620CD0_UnselectAllScreenshotsMessage_Create.cpp
// FUNCTION: 0x00620CD0
Messages::Message *UnselectAllScreenshotsMessage::Create()
{
    return new UnselectAllScreenshotsMessage();
}

// From src/Messaging/0x006217B0_UnselectAllScreenshotsMessage_GetType.cpp
// FUNCTION: 0x006217B0
void *UnselectAllScreenshotsMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006217E0_UnselectAllScreenshotsMessage_Clone.cpp
// FUNCTION: 0x006217E0
void *UnselectAllScreenshotsMessage::Clone()
{
    return new UnselectAllScreenshotsMessage(*this);
}

// From src/Messaging/0x00621850_UnselectAllScreenshotsMessage_InitType.cpp
// FUNCTION: 0x00621850
void UnselectAllScreenshotsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621870_UnselectAllScreenshotsMessage_GetName.cpp
// FUNCTION: 0x00621870
void *UnselectAllScreenshotsMessage::GetName()
{
    static ECBase::ECString s_name(L"UnselectAllScreenshotsMessage");
    return &s_name;
}
