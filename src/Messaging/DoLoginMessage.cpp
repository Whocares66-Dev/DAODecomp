#include "DoLoginMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo DoLoginMessage::s_classInfo = {-1, 0};
unsigned int DoLoginMessage::GetType::s_guard;

// From src/Messaging/0x00619550_DoLoginMessage_Create.cpp
// FUNCTION: 0x00619550
void *__cdecl DoLoginMessage::Create()
{
    return new DoLoginMessage();
}

// From src/Messaging/0x00619B50_DoLoginMessage_GetType.cpp
// FUNCTION: 0x00619B50
void *DoLoginMessage::GetType()
{
    if ((DoLoginMessage::GetType::s_guard & 1) == 0)
    {
        DoLoginMessage::GetType::s_guard = DoLoginMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00619B80_DoLoginMessage_Clone.cpp
// FUNCTION: 0x00619B80
void *DoLoginMessage::Clone()
{
    return new DoLoginMessage(*this);
}

// From src/Messaging/0x00619BF0_DoLoginMessage_InitType.cpp
// FUNCTION: 0x00619BF0
void DoLoginMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00619C10_DoLoginMessage_GetName.cpp
// FUNCTION: 0x00619C10
void *DoLoginMessage::GetName()
{
    static ECBase::ECString s_name(L"DoLoginMessage");
    return &s_name;
}
