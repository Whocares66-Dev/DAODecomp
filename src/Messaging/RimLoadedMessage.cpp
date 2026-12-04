// The original translation unit of the object 0x004E4230..0x004E4300 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "RimLoadedMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include <new>

Messages::ClassInfo RimLoadedMessage::s_classInfo = {-1, 0};

unsigned int RimLoadedMessage::GetType::s_guard;

#include "RimUnloadedMessage.h"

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

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void RimLoadedMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(reinterpret_cast<ECBase::ECString *>(rimName.storage));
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

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void RimUnloadedMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(reinterpret_cast<ECBase::ECString *>(name.storage));
}
