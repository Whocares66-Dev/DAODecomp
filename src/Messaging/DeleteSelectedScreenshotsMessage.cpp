#include "DeleteSelectedScreenshotsMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo DeleteSelectedScreenshotsMessage::s_classInfo = {-1, 0};
unsigned int DeleteSelectedScreenshotsMessage::GetType::s_guard;

// From src/Messaging/0x00620C70_DeleteSelectedScreenshotsMessage_Create.cpp
// FUNCTION: 0x00620C70
void *DeleteSelectedScreenshotsMessage::Create()
{
    return new DeleteSelectedScreenshotsMessage();
}

// From src/Messaging/0x00621680_DeleteSelectedScreenshotsMessage_GetType.cpp
// FUNCTION: 0x00621680
void *DeleteSelectedScreenshotsMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006216B0_DeleteSelectedScreenshotsMessage_Clone.cpp
// FUNCTION: 0x006216B0
void *DeleteSelectedScreenshotsMessage::Clone()
{
    return new DeleteSelectedScreenshotsMessage(*this);
}

// From src/Messaging/0x00621720_DeleteSelectedScreenshotsMessage_InitType.cpp
// FUNCTION: 0x00621720
void DeleteSelectedScreenshotsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621740_DeleteSelectedScreenshotsMessage_GetName.cpp
// FUNCTION: 0x00621740
void *DeleteSelectedScreenshotsMessage::GetName()
{
    static ECBase::ECString s_name(L"DeleteSelectedScreenshotsMessage");
    return &s_name;
}
