#include "../../include/UploadScreenshotsMessage.h"

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00720880_UploadScreenshotsMessage_Create.cpp
// FUNCTION: 0x00720880
void * UploadScreenshotsMessage::Create()
{
    return new UploadScreenshotsMessage();
}

// From src/Messaging/0x00720A70_UploadScreenshotsMessage_GetType.cpp
// FUNCTION: 0x00720A70
void * UploadScreenshotsMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00720AA0_UploadScreenshotsMessage_Clone.cpp
// FUNCTION: 0x00720AA0
void * UploadScreenshotsMessage::Clone()
{
    return new UploadScreenshotsMessage(*this);
}

// From src/Messaging/0x00720B10_UploadScreenshotsMessage_InitType.cpp
// FUNCTION: 0x00720B10
void * UploadScreenshotsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void *)0x1;
}

// From src/Messaging/0x00720B30_UploadScreenshotsMessage_GetName.cpp
// FUNCTION: 0x00720B30
void * UploadScreenshotsMessage::GetName()
{
    static std::wstring s_name(L"UploadScreenshotsMessage");
    return &s_name;
}
