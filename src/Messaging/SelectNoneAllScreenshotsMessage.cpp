#include "SelectNoneAllScreenshotsMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectNoneAllScreenshotsMessage::s_classInfo = {-1, 0};
unsigned int SelectNoneAllScreenshotsMessage::GetType::s_guard;

// From src/Messaging/0x007208E0_SelectNoneAllScreenshotsMessage_Create.cpp
// FUNCTION: 0x007208E0
void *SelectNoneAllScreenshotsMessage::Create()
{
    return new SelectNoneAllScreenshotsMessage();
}

// From src/Messaging/0x00720BA0_SelectNoneAllScreenshotsMessage_GetType.cpp
// FUNCTION: 0x00720BA0
void *SelectNoneAllScreenshotsMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00720BD0_SelectNoneAllScreenshotsMessage_Clone.cpp
// FUNCTION: 0x00720BD0
void *SelectNoneAllScreenshotsMessage::Clone()
{
    return new SelectNoneAllScreenshotsMessage(*this);
}

// From src/Messaging/0x00720C40_SelectNoneAllScreenshotsMessage_InitType.cpp
// FUNCTION: 0x00720C40
void SelectNoneAllScreenshotsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00720C60_SelectNoneAllScreenshotsMessage_GetName.cpp
// FUNCTION: 0x00720C60
void *SelectNoneAllScreenshotsMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectNoneAllScreenshotsMessage");
    return &s_name;
}
