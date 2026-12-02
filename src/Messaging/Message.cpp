#include "Messages/Message.h"

// From src/Messaging/0x004D2070_Messages_Message_Message.cpp
// FUNCTION: 0x004D2070
Messages::Message::Message()
{
    ++s_instanceCount;
}

// From src/Messaging/0x004D2080_Messages_Message_Message_copy.cpp
// FUNCTION: 0x004D2080
Messages::Message::Message(const Message &other)
{
    ++s_instanceCount;
}

// From src/Messaging/0x004D20A0_Messages_Message_Message.cpp
// FUNCTION: 0x004D20A0
Messages::Message::~Message()
{
    --s_instanceCount;
}

// FUNCTION: 0x004D20B0
void *Messages::Message::GetType()
{
    return &s_classInfo;
}

void Messages::Message::InitType()
{
}
void Messages::Message::vf0C()
{
}
void Messages::Message::Read(void *stream)
{
}

int Messages::Message::s_instanceCount;
