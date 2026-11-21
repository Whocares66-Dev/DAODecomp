#include "../../include/SelectPreviousHostileTargetMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x007728A0_SelectPreviousHostileTargetMessage_GetType.cpp
// FUNCTION: 0x007728A0
void* SelectPreviousHostileTargetMessage::GetType()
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

// From src/Messaging/0x007728E0_SelectPreviousHostileTargetMessage_InitType.cpp
// FUNCTION: 0x007728E0
void * SelectPreviousHostileTargetMessage::InitType()
{
    if ((SelectPreviousHostileTargetMessage::GetType::s_guard & 1) == 0) {
        SelectPreviousHostileTargetMessage::GetType::s_guard = SelectPreviousHostileTargetMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00777400_SelectPreviousHostileTargetMessage_Create.cpp
// FUNCTION: 0x00777400
Messages::GameMessage* SelectPreviousHostileTargetMessage::Create()
{
    return new SelectPreviousHostileTargetMessage();
}

// From src/Messaging/0x0077B5A0_SelectPreviousHostileTargetMessage_Clone.cpp
// FUNCTION: 0x0077B5A0
void * SelectPreviousHostileTargetMessage::Clone()
{
    return new SelectPreviousHostileTargetMessage(*this);
}

// From src/Messaging/0x0077B610_SelectPreviousHostileTargetMessage_GetName.cpp
// FUNCTION: 0x0077B610
void * SelectPreviousHostileTargetMessage::GetName()
{
    static std::wstring s_name(L"SelectPreviousHostileTargetMessage");
    return &s_name;
}
