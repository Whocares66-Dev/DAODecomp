#include "../../include/GUICursorRightButtonUpMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00771FE0_GUICursorRightButtonUpMessage_GetType.cpp
// FUNCTION: 0x00771FE0
void* GUICursorRightButtonUpMessage::GetType()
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

// From src/Messaging/0x00772020_GUICursorRightButtonUpMessage_InitType.cpp
// FUNCTION: 0x00772020
void * GUICursorRightButtonUpMessage::InitType()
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

// From src/Messaging/0x00777100_GUICursorRightButtonUpMessage_Create.cpp
// FUNCTION: 0x00777100
void * GUICursorRightButtonUpMessage::Create()
{
    return new GUICursorRightButtonUpMessage();
}

// From src/Messaging/0x0077A950_GUICursorRightButtonUpMessage_Clone.cpp
// FUNCTION: 0x0077A950
void * GUICursorRightButtonUpMessage::Clone()
{
    return new GUICursorRightButtonUpMessage(*this);
}

// From src/Messaging/0x0077A9C0_GUICursorRightButtonUpMessage_GetName.cpp
// FUNCTION: 0x0077A9C0
void * GUICursorRightButtonUpMessage::GetName()
{
    static std::wstring s_name(L"GUICursorRightButtonUpMessage");
    return &s_name;
}
