#include "InventoryClosedMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo InventoryClosedMessage::s_classInfo = {-1, 0};
unsigned int InventoryClosedMessage::GetType::s_guard;

// From src/Messaging/0x0074BE60_InventoryClosedMessage_GetType.cpp
// FUNCTION: 0x0074BE60
void *InventoryClosedMessage::GetType()
{
    if ((InventoryClosedMessage::GetType::s_guard & 1) == 0)
    {
        InventoryClosedMessage::GetType::s_guard = InventoryClosedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773C10_InventoryClosedMessage_InitType.cpp
// FUNCTION: 0x00773C10
void InventoryClosedMessage::InitType()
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

// From src/Messaging/0x00778610_InventoryClosedMessage_Create.cpp
// FUNCTION: 0x00778610
Messages::Message *InventoryClosedMessage::Create()
{
    return new InventoryClosedMessage();
}

// From src/Messaging/0x0077D0E0_InventoryClosedMessage_Clone.cpp
// FUNCTION: 0x0077D0E0
void *InventoryClosedMessage::Clone()
{
    return new InventoryClosedMessage(*this);
}

// From src/Messaging/0x0077D150_InventoryClosedMessage_GetName.cpp
// FUNCTION: 0x0077D150
void *InventoryClosedMessage::GetName()
{
    static ECBase::ECString s_name(L"InventoryClosedMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void InventoryClosedMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void InventoryClosedMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void InventoryClosedMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void InventoryClosedMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void InventoryClosedMessage::vf20(int,int,int,int)
{}
