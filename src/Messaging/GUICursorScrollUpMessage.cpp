#include "../../include/GUICursorScrollUpMessage.h"

extern unsigned int DAT_00C1D264;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

extern "C" int atexit(void (__cdecl *func)(void));

void FUN_00AD7FC0();

// From src/Messaging/0x007721C0_GUICursorScrollUpMessage_GetType.cpp
// FUNCTION: 0x007721C0
void* GUICursorScrollUpMessage::GetType()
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

// From src/Messaging/0x00772200_GUICursorScrollUpMessage_InitType.cpp
// FUNCTION: 0x00772200
void* GUICursorScrollUpMessage::InitType()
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

// From src/Messaging/0x00777220_GUICursorScrollUpMessage_Create.cpp
// FUNCTION: 0x00777220
Messages::Message * GUICursorScrollUpMessage::Create()
{
    return new GUICursorScrollUpMessage();
}

// From src/Messaging/0x0077ABF0_GUICursorScrollUpMessage_Clone.cpp
// FUNCTION: 0x0077ABF0
void * GUICursorScrollUpMessage::Clone()
{
    return new GUICursorScrollUpMessage(*this);
}

// From src/Messaging/0x0077AC60_GUICursorScrollUpMessage_GetName.cpp
// FUNCTION: 0x0077AC60
void * GUICursorScrollUpMessage::GetName()
{
    static std::wstring s_name(L"GUICursorScrollUpMessage");
    return &s_name;
}
