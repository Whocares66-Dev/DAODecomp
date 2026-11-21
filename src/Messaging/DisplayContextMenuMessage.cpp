#include "../../include/DisplayContextMenuMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

void FUN_00AD8230();

// From src/Messaging/0x007739F0_DisplayContextMenuMessage_GetType.cpp
// FUNCTION: 0x007739F0
void* DisplayContextMenuMessage::GetType()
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

// From src/Messaging/0x00773A30_DisplayContextMenuMessage_InitType.cpp
// FUNCTION: 0x00773A30
void * DisplayContextMenuMessage::InitType()
{
    if ((DisplayContextMenuMessage::GetType::s_guard & 1) == 0) {
        DisplayContextMenuMessage::GetType::s_guard = DisplayContextMenuMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (Messages::GameMessage::GetType::s_guard & 1) == 0) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x007784D0_DisplayContextMenuMessage_Create.cpp
// FUNCTION: 0x007784D0
DisplayContextMenuMessage * DisplayContextMenuMessage::Create()
{
    return new DisplayContextMenuMessage();
}

// From src/Messaging/0x0077CE30_DisplayContextMenuMessage_Clone.cpp
// FUNCTION: 0x0077CE30
void * DisplayContextMenuMessage::Clone()
{
    return new DisplayContextMenuMessage(*this);
}

// From src/Messaging/0x0077CEA0_DisplayContextMenuMessage_GetName.cpp
// FUNCTION: 0x0077CEA0
void * DisplayContextMenuMessage::GetName()
{
    static std::wstring s_name(L"DisplayContextMenuMessage");
    return &s_name;
}
