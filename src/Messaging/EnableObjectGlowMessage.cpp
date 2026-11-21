#include "../../include/EnableObjectGlowMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x0070AFF0_EnableObjectGlowMessage_GetType.cpp
// FUNCTION: 0x0070AFF0
void * EnableObjectGlowMessage::GetType()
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

// From src/Messaging/0x0070B030_EnableObjectGlowMessage_InitType.cpp
// FUNCTION: 0x0070B030
void * EnableObjectGlowMessage::InitType()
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

// From src/Messaging/0x0070C360_EnableObjectGlowMessage_Clone.cpp
// FUNCTION: 0x0070C360
void * EnableObjectGlowMessage::Clone()
{
    return new EnableObjectGlowMessage(*this);
}

// From src/Messaging/0x0070C3D0_EnableObjectGlowMessage_GetName.cpp
// FUNCTION: 0x0070C3D0
void * EnableObjectGlowMessage::GetName()
{
    static std::wstring s_name(L"EnableObjectGlowMessage");
    return &s_name;
}

// From src/Messaging/0x007794E0_EnableObjectGlowMessage_Create.cpp
// FUNCTION: 0x007794E0
Messages::Message * EnableObjectGlowMessage::Create()
{
    return new EnableObjectGlowMessage();
}
