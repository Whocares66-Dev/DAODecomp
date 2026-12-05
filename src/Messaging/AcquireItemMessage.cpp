// The original translation unit of the object 0x0069E320..0x0077C9D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "AcquireItemMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include "DropItemMessage.h"
#include "UnequipItemMessage.h"

Messages::ClassInfo AcquireItemMessage::s_classInfo = {-1, 0};

unsigned int AcquireItemMessage::GetType::s_guard;

// From src/Messaging/0x0069E320_AcquireItemMessage_GetType.cpp
// FUNCTION: 0x0069E320
void *AcquireItemMessage::GetType()
{
    if ((AcquireItemMessage::GetType::s_guard & 1) == 0)
    {
        AcquireItemMessage::GetType::s_guard = AcquireItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0069E360_DropItemMessage_GetType.cpp
// FUNCTION: 0x0069E360
void *DropItemMessage::GetType()
{
    if ((DropItemMessage::GetType::s_guard & 1) == 0)
    {
        DropItemMessage::GetType::s_guard = DropItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0069E3A0_UnequipItemMessage_GetType.cpp
// FUNCTION: 0x0069E3A0
void *UnequipItemMessage::GetType()
{
    if ((UnequipItemMessage::GetType::s_guard & 1) == 0)
    {
        UnequipItemMessage::GetType::s_guard = UnequipItemMessage::GetType::s_guard | 1;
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
