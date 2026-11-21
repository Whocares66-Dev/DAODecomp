#include "../../include/OpenTechnicalHelpMessage.h"

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x004B2540_OpenTechnicalHelpMessage_GetType.cpp
// FUNCTION: 0x004B2540
void * OpenTechnicalHelpMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x004B2570_OpenTechnicalHelpMessage_InitType.cpp
// FUNCTION: 0x004B2570
void * OpenTechnicalHelpMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void *)0x1;
}

// From src/Messaging/0x004B3140_OpenTechnicalHelpMessage_Create.cpp
// FUNCTION: 0x004B3140
void * OpenTechnicalHelpMessage::Create()
{
    return new OpenTechnicalHelpMessage();
}

// From src/Messaging/0x004B34F0_OpenTechnicalHelpMessage_Clone.cpp
// FUNCTION: 0x004B34F0
void * OpenTechnicalHelpMessage::Clone()
{
    return new OpenTechnicalHelpMessage(*this);
}

// From src/Messaging/0x004B3560_OpenTechnicalHelpMessage_GetName.cpp
// FUNCTION: 0x004B3560
void * OpenTechnicalHelpMessage::GetName()
{
    static std::wstring s_name(L"OpenTechnicalHelpMessage");
    return &s_name;
}
