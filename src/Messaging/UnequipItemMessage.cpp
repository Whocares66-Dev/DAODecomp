#include "../../include/UnequipItemMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C3554C;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x0069E3A0_UnequipItemMessage_GetType.cpp
// FUNCTION: 0x0069E3A0
void* UnequipItemMessage::GetType()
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

// From src/Messaging/0x007738F0_UnequipItemMessage_InitType.cpp
// FUNCTION: 0x007738F0
void* UnequipItemMessage::InitType()
{
    if ((DAT_00C3554C & 1) == 0) {
        DAT_00C3554C = DAT_00C3554C | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((int)s_classInfo.name == -1 && (DAT_00C1D264 & 1) == 0) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00778A70_UnequipItemMessage_Create.cpp
// FUNCTION: 0x00778A70
void* UnequipItemMessage::Create()
{
    return new UnequipItemMessage();
}

// From src/Messaging/0x0077CC70_UnequipItemMessage_Clone.cpp
// FUNCTION: 0x0077CC70
void* UnequipItemMessage::Clone()
{
    return new UnequipItemMessage(*this);
}

// From src/Messaging/0x0077CCE0_UnequipItemMessage_GetName.cpp
// FUNCTION: 0x0077CCE0
void* UnequipItemMessage::GetName()
{
    static std::wstring s_name(L"UnequipItemMessage");
    return &s_name;
}
