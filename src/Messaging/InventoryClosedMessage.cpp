#include "../../include/InventoryClosedMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x0074BE60_InventoryClosedMessage_GetType.cpp
// FUNCTION: 0x0074BE60
void* InventoryClosedMessage::GetType()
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

// From src/Messaging/0x00773C10_InventoryClosedMessage_InitType.cpp
// FUNCTION: 0x00773C10
void* InventoryClosedMessage::InitType()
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

// From src/Messaging/0x00778610_InventoryClosedMessage_Create.cpp
// FUNCTION: 0x00778610
Messages::Message * InventoryClosedMessage::Create()
{
    return new InventoryClosedMessage();
}

// From src/Messaging/0x0077D0E0_InventoryClosedMessage_Clone.cpp
// FUNCTION: 0x0077D0E0
void * InventoryClosedMessage::Clone()
{
    return new InventoryClosedMessage(*this);
}

// From src/Messaging/0x0077D150_InventoryClosedMessage_GetName.cpp
// FUNCTION: 0x0077D150
void * InventoryClosedMessage::GetName()
{
    static std::wstring s_name(L"InventoryClosedMessage");
    return &s_name;
}
