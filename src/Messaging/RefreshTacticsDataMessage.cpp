#include "../../include/RefreshTacticsDataMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

extern "C" int __cdecl atexit(void (__cdecl* func)(void));

// From src/Messaging/0x007AC2A0_RefreshTacticsDataMessage_GetType.cpp
// FUNCTION: 0x007AC2A0
void* RefreshTacticsDataMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007AC2E0_RefreshTacticsDataMessage_InitType.cpp
// FUNCTION: 0x007AC2E0
void * RefreshTacticsDataMessage::InitType()
{
    if ((RefreshTacticsDataMessage::GetType::s_guard & 1) == 0) {
        RefreshTacticsDataMessage::GetType::s_guard = RefreshTacticsDataMessage::GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (((int)s_classInfo.name == -1) && ((DAT_00C1D264 & 1) == 0)) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x007AC660_RefreshTacticsDataMessage_Create.cpp
// FUNCTION: 0x007AC660
void * RefreshTacticsDataMessage::Create()
{
    return new RefreshTacticsDataMessage();
}

// From src/Messaging/0x007ACAE0_RefreshTacticsDataMessage_Clone.cpp
// FUNCTION: 0x007ACAE0
void * RefreshTacticsDataMessage::Clone()
{
    return new RefreshTacticsDataMessage(*this);
}

// From src/Messaging/0x007ACB50_RefreshTacticsDataMessage_GetName.cpp
// FUNCTION: 0x007ACB50
void * RefreshTacticsDataMessage::GetName()
{
    static std::wstring s_name(L"RefreshTacticsDataMessage");
    return &s_name;
}
