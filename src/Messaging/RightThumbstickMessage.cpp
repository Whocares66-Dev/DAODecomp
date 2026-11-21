#include "../../include/RightThumbstickMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00775490_RightThumbstickMessage_GetType.cpp
// FUNCTION: 0x00775490
void* RightThumbstickMessage::GetType()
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

// From src/Messaging/0x007754D0_RightThumbstickMessage_InitType.cpp
// FUNCTION: 0x007754D0
void* RightThumbstickMessage::InitType()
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

// From src/Messaging/0x00779080_RightThumbstickMessage_Create.cpp
// FUNCTION: 0x00779080
Messages::Message * RightThumbstickMessage::Create()
{
    return new RightThumbstickMessage();
}

// From src/Messaging/0x0077F300_RightThumbstickMessage_Clone.cpp
// FUNCTION: 0x0077F300
void * RightThumbstickMessage::Clone()
{
    return new RightThumbstickMessage(*this);
}

// From src/Messaging/0x0077F370_RightThumbstickMessage_GetName.cpp
// FUNCTION: 0x0077F370
void* RightThumbstickMessage::GetName()
{
    static std::wstring s_name(L"RightThumbstickMessage");
    return &s_name;
}
