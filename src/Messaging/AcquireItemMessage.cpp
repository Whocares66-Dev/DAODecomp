#include "AcquireItemMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo AcquireItemMessage::s_classInfo = {-1, 0};
unsigned int AcquireItemMessage::GetType::s_guard;

// From src/Messaging/0x0069E320_AcquireItemMessage_GetType.cpp
// FUNCTION: 0x0069E320
void *AcquireItemMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007736C0_AcquireItemMessage_InitType.cpp
// FUNCTION: 0x007736C0
void AcquireItemMessage::InitType()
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

// FUNCTION: 0x007749C0
void AcquireItemMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&itemId);
}

// From src/Messaging/0x00778870_AcquireItemMessage_Create.cpp
// FUNCTION: 0x00778870
void *AcquireItemMessage::Create()
{
    return new AcquireItemMessage();
}

// From src/Messaging/0x0077C8F0_AcquireItemMessage_Clone.cpp
// FUNCTION: 0x0077C8F0
void *AcquireItemMessage::Clone()
{
    return new AcquireItemMessage(*this);
}

// From src/Messaging/0x0077C960_AcquireItemMessage_GetName.cpp
// FUNCTION: 0x0077C960
void *AcquireItemMessage::GetName()
{
    static ECBase::ECString s_name(L"AcquireItemMessage");
    return &s_name;
}
