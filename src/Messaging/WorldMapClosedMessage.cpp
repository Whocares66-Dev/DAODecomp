#include "WorldMapClosedMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo WorldMapClosedMessage::s_classInfo = {-1, 0};
unsigned int WorldMapClosedMessage::GetType::s_guard;

// From src/Messaging/0x006FFCA0_WorldMapClosedMessage_GetType.cpp
// FUNCTION: 0x006FFCA0
void *WorldMapClosedMessage::GetType()
{
    if ((WorldMapClosedMessage::GetType::s_guard & 1) == 0)
    {
        WorldMapClosedMessage::GetType::s_guard = WorldMapClosedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006FFCE0_WorldMapClosedMessage_InitType.cpp
// FUNCTION: 0x006FFCE0
void WorldMapClosedMessage::InitType()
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

// From src/Messaging/0x00700250_WorldMapClosedMessage_Clone.cpp
// FUNCTION: 0x00700250
void *WorldMapClosedMessage::Clone()
{
    return new WorldMapClosedMessage(*this);
}

// From src/Messaging/0x007002C0_WorldMapClosedMessage_GetName.cpp
// FUNCTION: 0x007002C0
void *WorldMapClosedMessage::GetName()
{
    static ECBase::ECString s_name(L"WorldMapClosedMessage");
    return &s_name;
}

// From src/Messaging/0x00776910_WorldMapClosedMessage_Create.cpp
// FUNCTION: 0x00776910
void *WorldMapClosedMessage::Create()
{
    return new WorldMapClosedMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void WorldMapClosedMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void WorldMapClosedMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void WorldMapClosedMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void WorldMapClosedMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void WorldMapClosedMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&value);
}
