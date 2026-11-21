#include "../../include/EquipItemMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C35548;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00773820_EquipItemMessage_GetType.cpp
// FUNCTION: 0x00773820
void* EquipItemMessage::GetType()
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

// From src/Messaging/0x00773860_EquipItemMessage_InitType.cpp
// FUNCTION: 0x00773860
void* EquipItemMessage::InitType()
{
    if ((DAT_00C35548 & 1) == 0) {
        DAT_00C35548 = DAT_00C35548 | 1;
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

// From src/Messaging/0x007789F0_EquipItemMessage_Create.cpp
// FUNCTION: 0x007789F0
void* EquipItemMessage::Create()
{
    return new EquipItemMessage();
}

// From src/Messaging/0x0077CB90_EquipItemMessage_Clone.cpp
// FUNCTION: 0x0077CB90
void* EquipItemMessage::Clone()
{
    return new EquipItemMessage(*this);
}

// From src/Messaging/0x0077CC00_EquipItemMessage_GetName.cpp
// FUNCTION: 0x0077CC00
void* EquipItemMessage::GetName()
{
    static std::wstring s_name(L"EquipItemMessage");
    return &s_name;
}
