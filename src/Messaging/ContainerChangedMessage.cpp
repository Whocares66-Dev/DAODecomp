#include "PCH/GUIPCH.h"
#include "ContainerChangedMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ContainerChangedMessage::s_classInfo = {-1, 0};
unsigned int ContainerChangedMessage::GetType::s_guard;

// From src/Messaging/0x00730B00_ContainerChangedMessage_GetType.cpp
// FUNCTION: 0x00730B00
void *ContainerChangedMessage::GetType()
{
    if ((ContainerChangedMessage::GetType::s_guard & 1) == 0)
    {
        ContainerChangedMessage::GetType::s_guard = ContainerChangedMessage::GetType::s_guard | 1;
        Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
    }
    return &s_classInfo;
}

// From src/Messaging/0x00730B30_ContainerChangedMessage_Clone.cpp
// FUNCTION: 0x00730B30
void *ContainerChangedMessage::Clone()
{
    return new ContainerChangedMessage(*this);
}

// From src/Messaging/0x00730BA0_ContainerChangedMessage_InitType.cpp
// FUNCTION: 0x00730BA0
void ContainerChangedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
    }
}

// From src/Messaging/0x00730BC0_ContainerChangedMessage_GetName.cpp
// FUNCTION: 0x00730BC0
void *ContainerChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"ContainerChangedMessage");
    return &s_name;
}
