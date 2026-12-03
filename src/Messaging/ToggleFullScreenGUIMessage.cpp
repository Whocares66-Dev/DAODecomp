#include "ToggleFullScreenGUIMessage.h"
#include "Messages/DataStream.h"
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleFullScreenGUIMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void ToggleFullScreenGUIMessage::vf0C()
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleFullScreenGUIMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleFullScreenGUIMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ToggleFullScreenGUIMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void ToggleFullScreenGUIMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}
