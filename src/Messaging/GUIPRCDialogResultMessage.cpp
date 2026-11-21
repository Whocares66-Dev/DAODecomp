#include "../../include/GUIPRCDialogResultMessage.h"

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00722D50_GUIPRCDialogResultMessage_Create.cpp
// FUNCTION: 0x00722D50
void* GUIPRCDialogResultMessage::Create()
{
    return new GUIPRCDialogResultMessage();
}

// From src/Messaging/0x00723410_GUIPRCDialogResultMessage_GetType.cpp
// FUNCTION: 0x00723410
void* GUIPRCDialogResultMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00723440_GUIPRCDialogResultMessage_Clone.cpp
// FUNCTION: 0x00723440
void* GUIPRCDialogResultMessage::Clone()
{
    return new GUIPRCDialogResultMessage(*this);
}

// From src/Messaging/0x007234B0_GUIPRCDialogResultMessage_InitType.cpp
// FUNCTION: 0x007234B0
void* GUIPRCDialogResultMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)1;
}

// From src/Messaging/0x007234D0_GUIPRCDialogResultMessage_GetName.cpp
// FUNCTION: 0x007234D0
void* GUIPRCDialogResultMessage::GetName()
{
    static std::wstring s_name(L"GUIPRCDialogResultMessage");
    return &s_name;
}
