#include "../../include/RestoreDefaultsMessage.h"

extern unsigned int DAT_00C1D264;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x005DD710_RestoreDefaultsMessage_GetType.cpp
// FUNCTION: 0x005DD710
void* RestoreDefaultsMessage::GetType()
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

// From src/Messaging/0x007758C0_RestoreDefaultsMessage_InitType.cpp
// FUNCTION: 0x007758C0
void* RestoreDefaultsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (Messages::GameMessage::GetType::s_guard & 1) == 0) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00779330_RestoreDefaultsMessage_Create.cpp
// FUNCTION: 0x00779330
void* RestoreDefaultsMessage::Create()
{
    return new RestoreDefaultsMessage();
}

// From src/Messaging/0x0077F780_RestoreDefaultsMessage_Clone.cpp
// FUNCTION: 0x0077F780
void* RestoreDefaultsMessage::Clone()
{
    return new RestoreDefaultsMessage(*this);
}

// From src/Messaging/0x0077F7F0_RestoreDefaultsMessage_GetName.cpp
// FUNCTION: 0x0077F7F0
void* RestoreDefaultsMessage::GetName()
{
    static std::wstring s_name(L"RestoreDefaultsMessage");
    return &s_name;
}
