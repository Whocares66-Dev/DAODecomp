#include "PCH/GUIPCH.h"
#include "SetAddInSeenMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SetAddInSeenMessage::s_classInfo = {-1, 0};
unsigned int SetAddInSeenMessage::GetType::s_guard;

// From src/Messaging/0x004B27F0_SetAddInSeenMessage_GetType.cpp
// FUNCTION: 0x004B27F0
void *SetAddInSeenMessage::GetType()
{
    if ((SetAddInSeenMessage::GetType::s_guard & 1) == 0)
    {
        SetAddInSeenMessage::GetType::s_guard = SetAddInSeenMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x004B2820_SetAddInSeenMessage_InitType.cpp
// FUNCTION: 0x004B2820
void SetAddInSeenMessage::InitType()
{
    if ((SetAddInSeenMessage::GetType::s_guard & 1) == 0)
    {
        SetAddInSeenMessage::GetType::s_guard = SetAddInSeenMessage::GetType::s_guard | 1;
        SetAddInSeenMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void SetAddInSeenMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&addInIndex);
}
