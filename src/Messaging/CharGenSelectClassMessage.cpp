#include "../../include/CharGenSelectClassMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

void* operator_new(unsigned int size);

// From src/Messaging/0x00734A50_CharGenSelectClassMessage_CharGenSelectClassMessage.cpp
// FUNCTION: 0x00734A50
inline CharGenSelectClassMessage::CharGenSelectClassMessage()
    : unk4(0), unk8(0), unkC(0), unk10(0)
{
}

// From src/Messaging/0x00734A70_CharGenSelectClassMessage_GetType.cpp
// FUNCTION: 0x00734A70
void* CharGenSelectClassMessage::GetType()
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

// From src/Messaging/0x00734AB0_CharGenSelectClassMessage_InitType.cpp
// FUNCTION: 0x00734AB0
void* CharGenSelectClassMessage::InitType()
{
    if ((CharGenSelectClassMessage::GetType::s_guard & 1) == 0) {
        CharGenSelectClassMessage::GetType::s_guard = CharGenSelectClassMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.name == (void*)-1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0)) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00734B10_CharGenSelectClassMessage_GetName.cpp
// FUNCTION: 0x00734B10
void* CharGenSelectClassMessage::GetName()
{
    static std::wstring s_name(L"CharGenSelectClassMessage");
    return &s_name;
}

// From src/Messaging/0x00735C90_CharGenSelectClassMessage_Create.cpp
// FUNCTION: 0x00735C90
void* CharGenSelectClassMessage::Create()
{
    return new CharGenSelectClassMessage();
}

// From src/Messaging/0x007362B0_CharGenSelectClassMessage_Clone.cpp
// FUNCTION: 0x007362B0
void* CharGenSelectClassMessage::Clone()
{
    return new CharGenSelectClassMessage(*this);
}

