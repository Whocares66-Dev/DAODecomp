#include "../../include/SetSaveLoadModeMessage.h"

extern unsigned int DAT_00C1D264;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00773150_SetSaveLoadModeMessage_GetType.cpp
// FUNCTION: 0x00773150
void* SetSaveLoadModeMessage::GetType()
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

// From src/Messaging/0x00773190_SetSaveLoadModeMessage_InitType.cpp
// FUNCTION: 0x00773190
void* SetSaveLoadModeMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (((int)s_classInfo.name == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0)) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00777AE0_SetSaveLoadModeMessage_Create.cpp
// FUNCTION: 0x00777AE0
void* SetSaveLoadModeMessage::Create()
{
    return new SetSaveLoadModeMessage();
}

// From src/Messaging/0x0077C020_SetSaveLoadModeMessage_Clone.cpp
// FUNCTION: 0x0077C020
void* SetSaveLoadModeMessage::Clone()
{
    return new SetSaveLoadModeMessage(*this);
}

// From src/Messaging/0x0077C090_SetSaveLoadModeMessage_GetName.cpp
// FUNCTION: 0x0077C090
void * SetSaveLoadModeMessage::GetName()
{
    static std::wstring s_name(L"SetSaveLoadModeMessage");
    return &s_name;
}
