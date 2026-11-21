#include "../../include/PopGUIScreenMessage.h"

extern unsigned int DAT_00C1D264;

__forceinline void* Messages::GameMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00606000_PopGUIScreenMessage_GetType.cpp
// FUNCTION: 0x00606000
void* PopGUIScreenMessage::GetType()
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

// From src/Messaging/0x00772F50_PopGUIScreenMessage_InitType.cpp
// FUNCTION: 0x00772F50
void* PopGUIScreenMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        GameMessage::GetType();
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1) {
        GameMessage::GetType();
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00777940_PopGUIScreenMessage_Create.cpp
// FUNCTION: 0x00777940
Messages::Message * PopGUIScreenMessage::Create()
{
    return new PopGUIScreenMessage();
}

// From src/Messaging/0x0077BCA0_PopGUIScreenMessage_Clone.cpp
// FUNCTION: 0x0077BCA0
void* PopGUIScreenMessage::Clone()
{
    return new PopGUIScreenMessage(*this);
}

// From src/Messaging/0x0077BD10_PopGUIScreenMessage_GetName.cpp
// FUNCTION: 0x0077BD10
void * PopGUIScreenMessage::GetName()
{
    static std::wstring s_name(L"PopGUIScreenMessage");
    return &s_name;
}
