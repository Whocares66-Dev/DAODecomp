#include "../../include/UploadSelectedScreenshotsMessage.h"

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00620C10_UploadSelectedScreenshotsMessage_Create.cpp
// FUNCTION: 0x00620C10
Messages::Message* UploadSelectedScreenshotsMessage::Create()
{
    return new UploadSelectedScreenshotsMessage();
}

// From src/Messaging/0x00621550_UploadSelectedScreenshotsMessage_GetType.cpp
// FUNCTION: 0x00621550
void* UploadSelectedScreenshotsMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00621580_UploadSelectedScreenshotsMessage_Clone.cpp
// FUNCTION: 0x00621580
void* UploadSelectedScreenshotsMessage::Clone()
{
    return new UploadSelectedScreenshotsMessage(*this);
}

// From src/Messaging/0x006215F0_UploadSelectedScreenshotsMessage_InitType.cpp
// FUNCTION: 0x006215F0
void* UploadSelectedScreenshotsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)1;
}

// From src/Messaging/0x00621610_UploadSelectedScreenshotsMessage_GetName.cpp
// FUNCTION: 0x00621610
void* UploadSelectedScreenshotsMessage::GetName()
{
    static std::wstring s_name(L"UploadSelectedScreenshotsMessage");
    return &s_name;
}
