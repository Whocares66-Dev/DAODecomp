#include "PerformAbilityOnPlayerMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PerformAbilityOnPlayerMessage::s_classInfo = {-1, 0};
unsigned int PerformAbilityOnPlayerMessage::GetType::s_guard;

// From src/Messaging/0x00774F40_PerformAbilityOnPlayerMessage_GetType.cpp
// FUNCTION: 0x00774F40
void *PerformAbilityOnPlayerMessage::GetType()
{
    if ((PerformAbilityOnPlayerMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityOnPlayerMessage::GetType::s_guard = PerformAbilityOnPlayerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774F80_PerformAbilityOnPlayerMessage_InitType.cpp
// FUNCTION: 0x00774F80
void PerformAbilityOnPlayerMessage::InitType()
{
    if ((PerformAbilityOnPlayerMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityOnPlayerMessage::GetType::s_guard = PerformAbilityOnPlayerMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00778390_PerformAbilityOnPlayerMessage_Create.cpp
// FUNCTION: 0x00778390
void *PerformAbilityOnPlayerMessage::Create()
{
    return new PerformAbilityOnPlayerMessage();
}

// From src/Messaging/0x0077EB20_PerformAbilityOnPlayerMessage_Clone.cpp
// FUNCTION: 0x0077EB20
void *PerformAbilityOnPlayerMessage::Clone()
{
    return new PerformAbilityOnPlayerMessage(*this);
}

// From src/Messaging/0x0077EB90_PerformAbilityOnPlayerMessage_GetName.cpp
// FUNCTION: 0x0077EB90
void *PerformAbilityOnPlayerMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformAbilityOnPlayerMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformAbilityOnPlayerMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformAbilityOnPlayerMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformAbilityOnPlayerMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformAbilityOnPlayerMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void PerformAbilityOnPlayerMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&field4);
}
