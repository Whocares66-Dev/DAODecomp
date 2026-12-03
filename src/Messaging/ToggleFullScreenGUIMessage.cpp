#include "ToggleFullScreenGUIMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ToggleFullScreenGUIMessage::s_classInfo = {-1, 0};
unsigned int ToggleFullScreenGUIMessage::GetType::s_guard;

// From src/Messaging/0x00605F20_ToggleFullScreenGUIMessage_GetType.cpp
// FUNCTION: 0x00605F20
void *ToggleFullScreenGUIMessage::GetType()
{
    if ((ToggleFullScreenGUIMessage::GetType::s_guard & 1) == 0)
    {
        ToggleFullScreenGUIMessage::GetType::s_guard = ToggleFullScreenGUIMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x00772C20_ToggleFullScreenGUIMessage_ToggleFullScreenGUIMessage.cpp
// FUNCTION: 0x00772C20
ToggleFullScreenGUIMessage::ToggleFullScreenGUIMessage() : Messages::GameMessage()
{
}

// From src/Messaging/0x00772C80_ToggleFullScreenGUIMessage_InitType.cpp
// FUNCTION: 0x00772C80
void ToggleFullScreenGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From
// src/Messaging/0x00772CE0_ToggleFullScreenGUIMessage_ToggleFullScreenGUIMessage_constToggleFullScreenGUIMe.cpp
// FUNCTION: 0x00772CE0
ToggleFullScreenGUIMessage::ToggleFullScreenGUIMessage(const ToggleFullScreenGUIMessage &other)
    : Messages::GameMessage(other), name(other.name)
{
}

// From src/Messaging/0x007776D0_ToggleFullScreenGUIMessage_Create.cpp
// FUNCTION: 0x007776D0
void *ToggleFullScreenGUIMessage::Create()
{
    return new ToggleFullScreenGUIMessage();
}

// From src/Messaging/0x0077BA00_ToggleFullScreenGUIMessage_Clone.cpp
// FUNCTION: 0x0077BA00
void *ToggleFullScreenGUIMessage::Clone()
{
    return new ToggleFullScreenGUIMessage(*this);
}

// From src/Messaging/0x0077BA70_ToggleFullScreenGUIMessage_GetName.cpp
// FUNCTION: 0x0077BA70
void *ToggleFullScreenGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleFullScreenGUIMessage");
    return &s_name;
}
