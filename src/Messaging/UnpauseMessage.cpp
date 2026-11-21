#include "../../include/UnpauseMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C34674;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00774800_UnpauseMessage_GetType.cpp
// FUNCTION: 0x00774800
void* UnpauseMessage::GetType()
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

// From src/Messaging/0x00774840_UnpauseMessage_InitType.cpp
// FUNCTION: 0x00774840
void * UnpauseMessage::InitType()
{
    if ((DAT_00C34674 & 1) == 0) {
        DAT_00C34674 = DAT_00C34674 | 1;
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

// From src/Messaging/0x007786D0_UnpauseMessage_Create.cpp
// FUNCTION: 0x007786D0
void * UnpauseMessage::Create()
{
    return new UnpauseMessage();
}

// From src/Messaging/0x0077E0A0_UnpauseMessage_Clone.cpp
// FUNCTION: 0x0077E0A0
void * UnpauseMessage::Clone()
{
    return new UnpauseMessage(*this);
}

// From src/Messaging/0x0077E110_UnpauseMessage_GetName.cpp
// FUNCTION: 0x0077E110
void * UnpauseMessage::GetName()
{
    static std::wstring s_name(L"UnpauseMessage");
    return &s_name;
}
