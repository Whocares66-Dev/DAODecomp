#include "../../include/CharGenUpdateBeardMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00734460_CharGenUpdateBeardMessage_GetType.cpp
// FUNCTION: 0x00734460
void* CharGenUpdateBeardMessage::GetType()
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

// From src/Messaging/0x007344A0_CharGenUpdateBeardMessage_CharGenUpdateBeardMessage.cpp
// FUNCTION: 0x007344A0
inline CharGenUpdateBeardMessage::CharGenUpdateBeardMessage()
{
    unk4 = 0;
}

// From src/Messaging/0x007344C0_CharGenUpdateBeardMessage_InitType.cpp
// FUNCTION: 0x007344C0
void * CharGenUpdateBeardMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1) {
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00735740_CharGenUpdateBeardMessage_Clone.cpp
// FUNCTION: 0x00735740
void * CharGenUpdateBeardMessage::Clone()
{
    return new CharGenUpdateBeardMessage(*this);
}

// From src/Messaging/0x007357B0_CharGenUpdateBeardMessage_GetName.cpp
// FUNCTION: 0x007357B0
void * CharGenUpdateBeardMessage::GetName()
{
    static std::wstring s_name(L"CharGenUpdateBeardMessage");
    return &s_name;
}

// From src/Messaging/0x007780C0_CharGenUpdateBeardMessage_Create.cpp
// FUNCTION: 0x007780C0
void * CharGenUpdateBeardMessage::Create()
{
    return new CharGenUpdateBeardMessage();
}


