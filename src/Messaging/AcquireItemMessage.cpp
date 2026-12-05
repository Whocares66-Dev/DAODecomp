#include "PCH/GUIPCH.h"
#include "AcquireItemMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo AcquireItemMessage::s_classInfo = {-1, 0};

unsigned int AcquireItemMessage::GetType::s_guard;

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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void AcquireItemMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AcquireItemMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AcquireItemMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void AcquireItemMessage::vf20(int, int, int, int)
{
}
