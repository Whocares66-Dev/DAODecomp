#include "RimLoadedMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include <new>

Messages::ClassInfo RimLoadedMessage::s_classInfo = {-1, 0};
unsigned int RimLoadedMessage::GetType::s_guard;

__forceinline RimLoadedMessage::NameStorage::NameStorage()
{
    reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString();
}
__forceinline RimLoadedMessage::NameStorage::NameStorage(const NameStorage &other)
{
    reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString(
        *reinterpret_cast<const ECBase::ECString *>(other.storage));
}
__forceinline RimLoadedMessage::NameStorage::NameStorage(const ECBase::ECString &name)
{
    reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString(name);
}
__forceinline RimLoadedMessage::NameStorage::~NameStorage()
{
    reinterpret_cast<ECBase::ECString *>(storage)->~ECString();
}

__forceinline RimLoadedMessage::NameStorage &RimLoadedMessage::NameStorage::operator=(const NameStorage &other)
{
    *reinterpret_cast<ECBase::ECString *>(storage) = *reinterpret_cast<const ECBase::ECString *>(other.storage);
    return *this;
}

// From src/Messaging/0x004E4230_RimLoadedMessage_GetType.cpp
// FUNCTION: 0x004E4230
void *RimLoadedMessage::GetType()
{
    if ((RimLoadedMessage::GetType::s_guard & 1) == 0)
    {
        RimLoadedMessage::GetType::s_guard = RimLoadedMessage::GetType::s_guard | 1;
        {
            if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
            {
                Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
                Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
            }
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007749E0_RimLoadedMessage_RimLoadedMessage.cpp
// FUNCTION: 0x007749E0
RimLoadedMessage::RimLoadedMessage()
{
}

// From src/Messaging/0x00774A40_RimLoadedMessage_InitType.cpp
// FUNCTION: 0x00774A40
void RimLoadedMessage::InitType()
{
    if ((RimLoadedMessage::GetType::s_guard & 1) == 0)
    {
        RimLoadedMessage::GetType::s_guard = RimLoadedMessage::GetType::s_guard | 1;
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
// src/Messaging/0x00774AA0_RimLoadedMessage_RimLoadedMessage_constRimLoadedMessage.cpp
// FUNCTION: 0x00774AA0
RimLoadedMessage::RimLoadedMessage(const RimLoadedMessage &other) : Messages::GameMessage(other), unk4(other.unk4)
{
}

// From src/Messaging/0x00778EE0_RimLoadedMessage_Create.cpp
// FUNCTION: 0x00778EE0
void *RimLoadedMessage::Create()
{
    return new RimLoadedMessage();
}

// From src/Messaging/0x0077E420_RimLoadedMessage_Clone.cpp
// FUNCTION: 0x0077E420
void *RimLoadedMessage::Clone()
{
    return new RimLoadedMessage(*this);
}

// From src/Messaging/0x0077E490_RimLoadedMessage_GetName.cpp
// FUNCTION: 0x0077E490
void *RimLoadedMessage::GetName()
{
    static ECBase::ECString s_name(L"RimLoadedMessage");
    return &s_name;
}

// From src/Messaging/0x00A58330_RimLoadedMessage_RimLoadedMessage_FromName.cpp
// FUNCTION: 0x00A58330
RimLoadedMessage::RimLoadedMessage(const ECBase::ECString &name) : Messages::GameMessage(), unk4(name)
{
}

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void RimLoadedMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(reinterpret_cast<ECBase::ECString *>(unk4.storage));
}
