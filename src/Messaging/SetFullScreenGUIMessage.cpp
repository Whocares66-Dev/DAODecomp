#include "SetFullScreenGUIMessage.h"
#include "Messages/DataStream.h"

// From
// src/Messaging/0x00605DB0_SetFullScreenGUIMessage_SetFullScreenGUIMessage_FromName.cpp
// FUNCTION: 0x00605DB0
SetFullScreenGUIMessage::SetFullScreenGUIMessage(const ECBase::ECString &n) : Messages::GameMessage(), name(n)
{
}

// From src/Messaging/0x00605E10_SetFullScreenGUIMessage_GetType.cpp
// FUNCTION: 0x00605E10
void *SetFullScreenGUIMessage::GetType()
{
    if ((SetFullScreenGUIMessage::GetType::s_guard & 1) == 0)
    {
        SetFullScreenGUIMessage::GetType::s_guard = SetFullScreenGUIMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00605E50_SetFullScreenGUIMessage_InitType.cpp
// FUNCTION: 0x00605E50
void SetFullScreenGUIMessage::InitType()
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
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From
// src/Messaging/0x00605EB0_SetFullScreenGUIMessage_SetFullScreenGUIMessage_constSetFullScreenGUIMessage.cpp
// FUNCTION: 0x00605EB0
SetFullScreenGUIMessage::SetFullScreenGUIMessage(const SetFullScreenGUIMessage &other)
    : Messages::GameMessage(other), name(other.name)
{
}

// From src/Messaging/0x0060A680_SetFullScreenGUIMessage_Clone.cpp
// FUNCTION: 0x0060A680
void *SetFullScreenGUIMessage::Clone()
{
    return new SetFullScreenGUIMessage(*this);
}

// From src/Messaging/0x0060A6F0_SetFullScreenGUIMessage_GetName.cpp
// FUNCTION: 0x0060A6F0
void *SetFullScreenGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"SetFullScreenGUIMessage");
    return &s_name;
}

// From
// src/Messaging/0x00772BC0_SetFullScreenGUIMessage_SetFullScreenGUIMessage.cpp
// FUNCTION: 0x00772BC0
SetFullScreenGUIMessage::SetFullScreenGUIMessage()
{
}

// From src/Messaging/0x00777660_SetFullScreenGUIMessage_Create.cpp
// FUNCTION: 0x00777660
void *SetFullScreenGUIMessage::Create()
{
    return new SetFullScreenGUIMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetFullScreenGUIMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetFullScreenGUIMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetFullScreenGUIMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetFullScreenGUIMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void SetFullScreenGUIMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}
