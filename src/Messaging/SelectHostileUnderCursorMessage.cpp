#include "../../include/SelectHostileUnderCursorMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00774050_SelectHostileUnderCursorMessage_GetType.cpp
// FUNCTION: 0x00774050
void* SelectHostileUnderCursorMessage::GetType()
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

// From src/Messaging/0x00774090_SelectHostileUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00774090
void * SelectHostileUnderCursorMessage::InitType()
{
    if ((SelectHostileUnderCursorMessage::GetType::s_guard & 1) == 0) {
        SelectHostileUnderCursorMessage::GetType::s_guard = SelectHostileUnderCursorMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00776550_SelectHostileUnderCursorMessage_Create.cpp
// FUNCTION: 0x00776550
void * SelectHostileUnderCursorMessage::Create()
{
    return new SelectHostileUnderCursorMessage();
}

// From src/Messaging/0x0077D700_SelectHostileUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077D700
void * SelectHostileUnderCursorMessage::Clone()
{
    return new SelectHostileUnderCursorMessage(*this);
}

// From src/Messaging/0x0077D770_SelectHostileUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077D770
void * SelectHostileUnderCursorMessage::GetName()
{
    static std::wstring s_name(L"SelectHostileUnderCursorMessage");
    return &s_name;
}
