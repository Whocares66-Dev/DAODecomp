#include "../../include/CharGenSelectLevelupClassMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C36984;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00733990_CharGenSelectLevelupClassMessage_GetType.cpp
// FUNCTION: 0x00733990
void* CharGenSelectLevelupClassMessage::GetType()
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

// From src/Messaging/0x007339D0_CharGenSelectLevelupClassMessage_InitType.cpp
// FUNCTION: 0x007339D0
void* CharGenSelectLevelupClassMessage::InitType()
{
    if ((DAT_00C36984 & 1) == 0) {
        DAT_00C36984 = DAT_00C36984 | 1;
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

// From src/Messaging/0x00733A30_CharGenSelectLevelupClassMessage_GetName.cpp
// FUNCTION: 0x00733A30
void* CharGenSelectLevelupClassMessage::GetName()
{
    static std::wstring s_name(L"CharGenSelectLevelupClassMessage");
    return (void*)&s_name;
}

// From src/Messaging/0x00733B00_CharGenSelectLevelupClassMessage_Create.cpp
// FUNCTION: 0x00733B00
void* CharGenSelectLevelupClassMessage::Create()
{
    CharGenSelectLevelupClassMessage* p = new CharGenSelectLevelupClassMessage();
    return p;
}

// From src/Messaging/0x00733B80_CharGenSelectLevelupClassMessage_Clone.cpp
// FUNCTION: 0x00733B80
void* CharGenSelectLevelupClassMessage::Clone()
{
    return new CharGenSelectLevelupClassMessage(*this);
}
