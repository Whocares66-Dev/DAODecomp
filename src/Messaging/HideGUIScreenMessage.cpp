#include "HideGUIScreenMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo HideGUIScreenMessage::s_classInfo = {-1, 0};
unsigned int HideGUIScreenMessage::GetType::s_guard;

// From
// src/Messaging/0x006FFB30_HideGUIScreenMessage_HideGUIScreenMessage_FromName.cpp
// FUNCTION: 0x006FFB30
HideGUIScreenMessage::HideGUIScreenMessage(const ECBase::ECString &screenName) : screenNameStr(screenName)
{
}

// From src/Messaging/0x006FFB90_HideGUIScreenMessage_GetType.cpp
// FUNCTION: 0x006FFB90
void *HideGUIScreenMessage::GetType()
{
    if ((HideGUIScreenMessage::GetType::s_guard & 1) == 0)
    {
        HideGUIScreenMessage::GetType::s_guard = HideGUIScreenMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006FFBD0_HideGUIScreenMessage_InitType.cpp
// FUNCTION: 0x006FFBD0
void HideGUIScreenMessage::InitType()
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
// src/Messaging/0x006FFC30_HideGUIScreenMessage_HideGUIScreenMessage_constHideGUIScreenMessage.cpp
// FUNCTION: 0x006FFC30
HideGUIScreenMessage::HideGUIScreenMessage(const HideGUIScreenMessage &other)
    : Messages::GameMessage(other), screenNameStr(other.screenNameStr)
{
}

// From src/Messaging/0x00700170_HideGUIScreenMessage_Clone.cpp
// FUNCTION: 0x00700170
void *HideGUIScreenMessage::Clone()
{
    return new HideGUIScreenMessage(*this);
}

// From src/Messaging/0x007001E0_HideGUIScreenMessage_GetName.cpp
// FUNCTION: 0x007001E0
void *HideGUIScreenMessage::GetName()
{
    static ECBase::ECString s_name(L"HideGUIScreenMessage");
    return &s_name;
}

// From src/Messaging/0x00772E90_HideGUIScreenMessage_HideGUIScreenMessage.cpp
// FUNCTION: 0x00772E90
HideGUIScreenMessage::HideGUIScreenMessage()
{
}

// From src/Messaging/0x00777860_HideGUIScreenMessage_Create.cpp
// FUNCTION: 0x00777860
void *HideGUIScreenMessage::Create()
{
    return new HideGUIScreenMessage();
}

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void HideGUIScreenMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&screenNameStr);
}
