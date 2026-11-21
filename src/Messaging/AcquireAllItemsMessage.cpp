#include "../../include/AcquireAllItemsMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00773720_AcquireAllItemsMessage_GetType.cpp
// FUNCTION: 0x00773720
void* AcquireAllItemsMessage::GetType()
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

// From src/Messaging/0x00773760_AcquireAllItemsMessage_InitType.cpp
// FUNCTION: 0x00773760
void* AcquireAllItemsMessage::InitType()
{
    if ((AcquireAllItemsMessage::GetType::s_guard & 1) == 0) {
        AcquireAllItemsMessage::GetType::s_guard = AcquireAllItemsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((int)s_classInfo.name == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x007788F0_AcquireAllItemsMessage_Create.cpp
// FUNCTION: 0x007788F0
void* AcquireAllItemsMessage::Create()
{
    return new AcquireAllItemsMessage();
}

// From src/Messaging/0x0077C9D0_AcquireAllItemsMessage_Clone.cpp
// FUNCTION: 0x0077C9D0
void * AcquireAllItemsMessage::Clone()
{
    AcquireAllItemsMessage* p = new AcquireAllItemsMessage(*this);
    return p;
}

// From src/Messaging/0x0077CA40_AcquireAllItemsMessage_GetName.cpp
// FUNCTION: 0x0077CA40
void * AcquireAllItemsMessage::GetName()
{
    static std::wstring s_name(L"AcquireAllItemsMessage");
    return &s_name;
}
