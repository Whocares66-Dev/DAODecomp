#include "../../include/OpenConsoleMessage.h"

extern unsigned int DAT_00C1D264;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00775F50_OpenConsoleMessage_GetType.cpp
// FUNCTION: 0x00775F50
void* OpenConsoleMessage::GetType()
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

// From src/Messaging/0x00775F90_OpenConsoleMessage_InitType.cpp
// FUNCTION: 0x00775F90
void * OpenConsoleMessage::InitType()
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

// From src/Messaging/0x00779A10_OpenConsoleMessage_Create.cpp
// FUNCTION: 0x00779A10
void * OpenConsoleMessage::Create()
{
    return new OpenConsoleMessage();
}

// From src/Messaging/0x00780040_OpenConsoleMessage_Clone.cpp
// FUNCTION: 0x00780040
void * OpenConsoleMessage::Clone()
{
    return new OpenConsoleMessage(*this);
}

// From src/Messaging/0x007800B0_OpenConsoleMessage_GetName.cpp
// FUNCTION: 0x007800B0
void * OpenConsoleMessage::GetName()
{
    static std::wstring s_name(L"OpenConsoleMessage");
    return &s_name;
}
