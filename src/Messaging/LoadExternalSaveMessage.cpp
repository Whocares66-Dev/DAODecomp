#include "LoadExternalSaveMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo LoadExternalSaveMessage::s_classInfo = {-1, 0};
unsigned int LoadExternalSaveMessage::GetType::s_guard;

__forceinline void LinkGameMessageParent()
{
    if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From
// src/Messaging/0x005D4380_LoadExternalSaveMessage_LoadExternalSaveMessage.cpp
// FUNCTION: 0x005D4380
LoadExternalSaveMessage::LoadExternalSaveMessage() : Messages::GameMessage()
{
}

// From src/Messaging/0x005D43E0_LoadExternalSaveMessage_GetType.cpp
// FUNCTION: 0x005D43E0
void *LoadExternalSaveMessage::GetType()
{
    if ((LoadExternalSaveMessage::GetType::s_guard & 1) == 0)
    {
        LoadExternalSaveMessage::GetType::s_guard = LoadExternalSaveMessage::GetType::s_guard | 1;
        LinkGameMessageParent();
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x005D4420_LoadExternalSaveMessage_InitType.cpp
// FUNCTION: 0x005D4420
void LoadExternalSaveMessage::InitType()
{
    if ((LoadExternalSaveMessage::GetType::s_guard & 1) == 0)
    {
        LoadExternalSaveMessage::GetType::s_guard = LoadExternalSaveMessage::GetType::s_guard | 1;
        LinkGameMessageParent();
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From
// src/Messaging/0x005D4480_LoadExternalSaveMessage_LoadExternalSaveMessage_constLoadExternalSaveMessage.cpp
// FUNCTION: 0x005D4480
LoadExternalSaveMessage::LoadExternalSaveMessage(const LoadExternalSaveMessage &other)
    : Messages::GameMessage(other), name(other.name)
{
}

// From src/Messaging/0x005D4EB0_LoadExternalSaveMessage_Clone.cpp
// FUNCTION: 0x005D4EB0
void *LoadExternalSaveMessage::Clone()
{
    return new LoadExternalSaveMessage(*this);
}

// From src/Messaging/0x005D4F50_LoadExternalSaveMessage_GetName.cpp
// FUNCTION: 0x005D4F50
void *LoadExternalSaveMessage::GetName()
{
    static ECBase::ECString s_name(L"LoadExternalSaveMessage");
    return &s_name;
}

// From src/Messaging/0x00777CB0_LoadExternalSaveMessage_Create.cpp
// FUNCTION: 0x00777CB0
void *LoadExternalSaveMessage::Create()
{
    return new LoadExternalSaveMessage();
}

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void LoadExternalSaveMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}
