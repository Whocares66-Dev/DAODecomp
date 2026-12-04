// The original translation unit of the object 0x0069E320..0x0069E3E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "AcquireItemMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

#include "DropItemMessage.h"

#include "UnequipItemMessage.h"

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
