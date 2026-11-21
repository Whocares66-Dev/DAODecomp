#include "../../include/DirtyPresetMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C389DC;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x007AC020_DirtyPresetMessage_GetType.cpp
// FUNCTION: 0x007AC020
void* DirtyPresetMessage::GetType()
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

// From src/Messaging/0x007AC060_DirtyPresetMessage_InitType.cpp
// FUNCTION: 0x007AC060
void * DirtyPresetMessage::InitType()
{
    if ((DAT_00C389DC & 1) == 0) {
        DAT_00C389DC = DAT_00C389DC | 1;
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

// From src/Messaging/0x007AC480_DirtyPresetMessage_Create.cpp
// FUNCTION: 0x007AC480
void * DirtyPresetMessage::Create()
{
    DirtyPresetMessage* p = new DirtyPresetMessage();
    return p;
}

// From src/Messaging/0x007AC760_DirtyPresetMessage_Clone.cpp
// FUNCTION: 0x007AC760
void * DirtyPresetMessage::Clone()
{
    DirtyPresetMessage* p = new DirtyPresetMessage(*this);
    return p;
}

// From src/Messaging/0x007AC7D0_DirtyPresetMessage_GetName.cpp
// FUNCTION: 0x007AC7D0
void * DirtyPresetMessage::GetName()
{
    static std::wstring s_name(L"DirtyPresetMessage");
    return &s_name;
}
