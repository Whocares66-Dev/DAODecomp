#include "PushGUIScreenMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

Messages::ClassInfo PushGUIScreenMessage::s_classInfo = {-1, 0};
unsigned int PushGUIScreenMessage::GetType::s_guard;

// From
// src/Messaging/0x0051B200_PushGUIScreenMessage_PushGUIScreenMessage_FromName.cpp
// FUNCTION: 0x0051B200
PushGUIScreenMessage::PushGUIScreenMessage(const ECBase::ECString &text) : name(text)
{
}

// From src/Messaging/0x0051B260_PushGUIScreenMessage_GetType.cpp
// FUNCTION: 0x0051B260
void *PushGUIScreenMessage::GetType()
{
    if ((PushGUIScreenMessage::GetType::s_guard & 1) == 0)
    {
        PushGUIScreenMessage::GetType::s_guard = PushGUIScreenMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0051B2A0_PushGUIScreenMessage_InitType.cpp
// FUNCTION: 0x0051B2A0
void PushGUIScreenMessage::InitType()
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
// src/Messaging/0x0051B300_PushGUIScreenMessage_PushGUIScreenMessage_constPushGUIScreenMessage.cpp
// FUNCTION: 0x0051B300
PushGUIScreenMessage::PushGUIScreenMessage(const PushGUIScreenMessage &other)
    : Messages::GameMessage(other), name(other.name)
{
}

// From src/Messaging/0x0051CB10_PushGUIScreenMessage_Clone.cpp
// FUNCTION: 0x0051CB10
void *PushGUIScreenMessage::Clone()
{
    return new PushGUIScreenMessage(*this);
}

// From src/Messaging/0x0051CB80_PushGUIScreenMessage_GetName.cpp
// FUNCTION: 0x0051CB80
void *PushGUIScreenMessage::GetName()
{
    static ECBase::ECString s_name(L"PushGUIScreenMessage");
    return &s_name;
}

// From src/Messaging/0x00772EF0_PushGUIScreenMessage_PushGUIScreenMessage.cpp
// FUNCTION: 0x00772EF0
PushGUIScreenMessage::PushGUIScreenMessage()
{
}

// From src/Messaging/0x007778D0_PushGUIScreenMessage_Create.cpp
// FUNCTION: 0x007778D0
void *PushGUIScreenMessage::Create()
{
    return new PushGUIScreenMessage();
}

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void PushGUIScreenMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}
