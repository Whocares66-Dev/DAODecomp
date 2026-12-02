#include "RimUnloadedMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RimUnloadedMessage::s_classInfo = {-1, 0};
unsigned int RimUnloadedMessage::GetType::s_guard;

__forceinline RimUnloadedMessage::NameStorage::NameStorage()
{
    reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString();
}
__forceinline RimUnloadedMessage::NameStorage::NameStorage(const NameStorage &other)
{
    reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString(
        *reinterpret_cast<const ECBase::ECString *>(other.storage));
}
__forceinline RimUnloadedMessage::NameStorage::NameStorage(const ECBase::ECString &name)
{
    reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString(name);
}
__forceinline RimUnloadedMessage::NameStorage::~NameStorage()
{
    reinterpret_cast<ECBase::ECString *>(storage)->~ECString();
}

// From src/Messaging/0x004E4270_RimUnloadedMessage_GetType.cpp
// FUNCTION: 0x004E4270
void *RimUnloadedMessage::GetType()
{
    if ((RimUnloadedMessage::GetType::s_guard & 1) == 0)
    {
        RimUnloadedMessage::GetType::s_guard = RimUnloadedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774B10_RimUnloadedMessage_RimUnloadedMessage.cpp
// FUNCTION: 0x00774B10
RimUnloadedMessage::RimUnloadedMessage()
{
}

// From src/Messaging/0x00774B70_RimUnloadedMessage_InitType.cpp
// FUNCTION: 0x00774B70
void RimUnloadedMessage::InitType()
{
    if ((RimUnloadedMessage::GetType::s_guard & 1) == 0)
    {
        RimUnloadedMessage::GetType::s_guard = RimUnloadedMessage::GetType::s_guard | 1;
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
// src/Messaging/0x00774BD0_RimUnloadedMessage_RimUnloadedMessage_constRimUnloadedMessage.cpp
// FUNCTION: 0x00774BD0
RimUnloadedMessage::RimUnloadedMessage(const RimUnloadedMessage &other) : Messages::GameMessage(other), name(other.name)
{
}

// From src/Messaging/0x00778F50_RimUnloadedMessage_Create.cpp
// FUNCTION: 0x00778F50
void *RimUnloadedMessage::Create()
{
    return new RimUnloadedMessage();
}

// From src/Messaging/0x0077E500_RimUnloadedMessage_Clone.cpp
// FUNCTION: 0x0077E500
void *RimUnloadedMessage::Clone()
{
    return new RimUnloadedMessage(*this);
}

// From src/Messaging/0x0077E570_RimUnloadedMessage_GetName.cpp
// FUNCTION: 0x0077E570
void *RimUnloadedMessage::GetName()
{
    static ECBase::ECString s_name(L"RimUnloadedMessage");
    return &s_name;
}

// From
// src/Messaging/0x00A58390_RimUnloadedMessage_RimUnloadedMessage_FromName.cpp
// FUNCTION: 0x00A58390
RimUnloadedMessage::RimUnloadedMessage(const ECBase::ECString &n) : name(n)
{
}

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void RimUnloadedMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(reinterpret_cast<ECBase::ECString *>(name.storage));
}
