#include "HideAbilityHeaderMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo HideAbilityHeaderMessage::s_classInfo = {-1, 0};
unsigned int HideAbilityHeaderMessage::GetType::s_guard;

// From src/Messaging/0x0069ED70_HideAbilityHeaderMessage_GetType.cpp
// FUNCTION: 0x0069ED70
void *HideAbilityHeaderMessage::GetType()
{
    if ((HideAbilityHeaderMessage::GetType::s_guard & 1) == 0)
    {
        HideAbilityHeaderMessage::GetType::s_guard = HideAbilityHeaderMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007759C0_HideAbilityHeaderMessage_InitType.cpp
// FUNCTION: 0x007759C0
void HideAbilityHeaderMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x00775A20
void HideAbilityHeaderMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt16(&field4);
    input->ReadUInt8(&field6);
}

// From src/Messaging/0x00779910_HideAbilityHeaderMessage_Create.cpp
// FUNCTION: 0x00779910
void *HideAbilityHeaderMessage::Create()
{
    return new HideAbilityHeaderMessage();
}

// From src/Messaging/0x0077F940_HideAbilityHeaderMessage_Clone.cpp
// FUNCTION: 0x0077F940
void *HideAbilityHeaderMessage::Clone()
{
    return new HideAbilityHeaderMessage(*this);
}

// From src/Messaging/0x0077F9B0_HideAbilityHeaderMessage_GetName.cpp
// FUNCTION: 0x0077F9B0
void *HideAbilityHeaderMessage::GetName()
{
    static ECBase::ECString s_name(L"HideAbilityHeaderMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void HideAbilityHeaderMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideAbilityHeaderMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideAbilityHeaderMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void HideAbilityHeaderMessage::vf20(int,int,int,int)
{}
