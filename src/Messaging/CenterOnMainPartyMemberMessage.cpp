#include "../../include/CenterOnMainPartyMemberMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00774190_CenterOnMainPartyMemberMessage_GetType.cpp
// FUNCTION: 0x00774190
void* CenterOnMainPartyMemberMessage::GetType()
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

// From src/Messaging/0x007741D0_CenterOnMainPartyMemberMessage_InitType.cpp
// FUNCTION: 0x007741D0
void* CenterOnMainPartyMemberMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (DAT_00C1D264 & 1) == 0) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00776610_CenterOnMainPartyMemberMessage_Create.cpp
// FUNCTION: 0x00776610
Messages::Message* CenterOnMainPartyMemberMessage::Create()
{
    return new CenterOnMainPartyMemberMessage();
}

// From src/Messaging/0x0077D8C0_CenterOnMainPartyMemberMessage_Clone.cpp
// FUNCTION: 0x0077D8C0
void * CenterOnMainPartyMemberMessage::Clone()
{
    return new CenterOnMainPartyMemberMessage(*this);
}

// From src/Messaging/0x0077D930_CenterOnMainPartyMemberMessage_GetName.cpp
// FUNCTION: 0x0077D930
void * CenterOnMainPartyMemberMessage::GetName()
{
    static std::wstring s_name(L"CenterOnMainPartyMemberMessage");
    return &s_name;
}
