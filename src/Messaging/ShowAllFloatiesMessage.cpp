#include "../../include/ShowAllFloatiesMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C36118;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00775190_ShowAllFloatiesMessage_GetType.cpp
// FUNCTION: 0x00775190
void* ShowAllFloatiesMessage::GetType()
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

// From src/Messaging/0x007751D0_ShowAllFloatiesMessage_InitType.cpp
// FUNCTION: 0x007751D0
void* ShowAllFloatiesMessage::InitType()
{
    if ((DAT_00C36118 & 1) == 0) {
        DAT_00C36118 = DAT_00C36118 | 1;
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

// From src/Messaging/0x00778D40_ShowAllFloatiesMessage_Create.cpp
// FUNCTION: 0x00778D40
void* ShowAllFloatiesMessage::Create()
{
    return new ShowAllFloatiesMessage();
}

// From src/Messaging/0x0077EDC0_ShowAllFloatiesMessage_Clone.cpp
// FUNCTION: 0x0077EDC0
void* ShowAllFloatiesMessage::Clone()
{
    return new ShowAllFloatiesMessage(*this);
}

// From src/Messaging/0x0077EE30_ShowAllFloatiesMessage_GetName.cpp
// FUNCTION: 0x0077EE30
void* ShowAllFloatiesMessage::GetName()
{
    static std::wstring s_name(L"ShowAllFloatiesMessage");
    return &s_name;
}
