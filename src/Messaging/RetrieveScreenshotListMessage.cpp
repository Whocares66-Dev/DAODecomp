#include "../../include/RetrieveScreenshotListMessage.h"

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00620B30_RetrieveScreenshotListMessage_Create.cpp
// FUNCTION: 0x00620B30
void * RetrieveScreenshotListMessage::Create()
{
    return new RetrieveScreenshotListMessage();
}

// From src/Messaging/0x006212C0_RetrieveScreenshotListMessage_GetType.cpp
// FUNCTION: 0x006212C0
void* RetrieveScreenshotListMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006212F0_RetrieveScreenshotListMessage_Clone.cpp
// FUNCTION: 0x006212F0
void * RetrieveScreenshotListMessage::Clone()
{
    return new RetrieveScreenshotListMessage(*this);
}

// From src/Messaging/0x00621360_RetrieveScreenshotListMessage_InitType.cpp
// FUNCTION: 0x00621360
void* RetrieveScreenshotListMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)0x1;
}

// From src/Messaging/0x00621380_RetrieveScreenshotListMessage_GetName.cpp
// FUNCTION: 0x00621380
void * RetrieveScreenshotListMessage::GetName()
{
    static std::wstring s_name(L"RetrieveScreenshotListMessage");
    return &s_name;
}
