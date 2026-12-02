#include "HandleOptionChangesMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo HandleOptionChangesMessage::s_classInfo = {-1, 0};
unsigned int HandleOptionChangesMessage::GetType::s_guard;

// From src/Messaging/0x00619A20_HandleOptionChangesMessage_Create.cpp
// FUNCTION: 0x00619A20
Messages::Message *HandleOptionChangesMessage::Create()
{
    return new HandleOptionChangesMessage();
}

// From src/Messaging/0x0061A9C0_HandleOptionChangesMessage_GetType.cpp
// FUNCTION: 0x0061A9C0
void *HandleOptionChangesMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A9F0_HandleOptionChangesMessage_Clone.cpp
// FUNCTION: 0x0061A9F0
void *HandleOptionChangesMessage::Clone()
{
    return new HandleOptionChangesMessage(*this);
}

// From src/Messaging/0x0061AA60_HandleOptionChangesMessage_InitType.cpp
// FUNCTION: 0x0061AA60
void HandleOptionChangesMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0061AA80_HandleOptionChangesMessage_GetName.cpp
// FUNCTION: 0x0061AA80
void *HandleOptionChangesMessage::GetName()
{
    static ECBase::ECString s_name(L"HandleOptionChangesMessage");
    return &s_name;
}
