#include "ContainerChangedMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ContainerChangedMessage::s_classInfo = {-1, 0};
unsigned int ContainerChangedMessage::GetType::s_guard;

// From src/Messaging/0x00730790_ContainerChangedMessage_Create.cpp
// FUNCTION: 0x00730790
void *ContainerChangedMessage::Create()
{
    return new ContainerChangedMessage();
}

// From src/Messaging/0x00730B00_ContainerChangedMessage_GetType.cpp
// FUNCTION: 0x00730B00
void *ContainerChangedMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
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
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00730BC0_ContainerChangedMessage_GetName.cpp
// FUNCTION: 0x00730BC0
void *ContainerChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"ContainerChangedMessage");
    return &s_name;
}
