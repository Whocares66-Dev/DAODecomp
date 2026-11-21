#include "../../include/ResumeGameMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    int unk[7];
};
}

// From src/Messaging/0x005D42E0_ResumeGameMessage_GetType.cpp
// FUNCTION: 0x005D42E0
void* ResumeGameMessage::GetType()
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

// From src/Messaging/0x005D4320_ResumeGameMessage_InitType.cpp
// FUNCTION: 0x005D4320
void* ResumeGameMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.name == (void*)-1) && ((DAT_00C1D264 & 1) == 0)) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x005D4DD0_ResumeGameMessage_Clone.cpp
// FUNCTION: 0x005D4DD0
void * ResumeGameMessage::Clone()
{
    return new ResumeGameMessage(*this);
}

// From src/Messaging/0x005D4E40_ResumeGameMessage_GetName.cpp
// FUNCTION: 0x005D4E40
void * ResumeGameMessage::GetName()
{
    static std::wstring s_name(L"ResumeGameMessage");
    return &s_name;
}

// From src/Messaging/0x00777C50_ResumeGameMessage_Create.cpp
// FUNCTION: 0x00777C50
void * ResumeGameMessage::Create()
{
    return new ResumeGameMessage();
}
