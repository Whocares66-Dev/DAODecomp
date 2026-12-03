#include "WorldMapSwapMapsMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo WorldMapSwapMapsMessage::s_classInfo = {-1, 0};
unsigned int WorldMapSwapMapsMessage::GetType::s_guard;

// From src/Messaging/0x006FFDE0_WorldMapSwapMapsMessage_GetType.cpp
// FUNCTION: 0x006FFDE0
void *WorldMapSwapMapsMessage::GetType()
{
    if ((WorldMapSwapMapsMessage::GetType::s_guard & 1) == 0)
    {
        WorldMapSwapMapsMessage::GetType::s_guard = WorldMapSwapMapsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006FFE20_WorldMapSwapMapsMessage_InitType.cpp
// FUNCTION: 0x006FFE20
void WorldMapSwapMapsMessage::InitType()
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

// From src/Messaging/0x00700410_WorldMapSwapMapsMessage_Clone.cpp
// FUNCTION: 0x00700410
void *WorldMapSwapMapsMessage::Clone()
{
    return new WorldMapSwapMapsMessage(*this);
}

// From src/Messaging/0x00700480_WorldMapSwapMapsMessage_GetName.cpp
// FUNCTION: 0x00700480
void *WorldMapSwapMapsMessage::GetName()
{
    static ECBase::ECString s_name(L"WorldMapSwapMapsMessage");
    return &s_name;
}

// From src/Messaging/0x00776990_WorldMapSwapMapsMessage_Create.cpp
// FUNCTION: 0x00776990
Messages::Message *WorldMapSwapMapsMessage::Create()
{
    return new WorldMapSwapMapsMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void WorldMapSwapMapsMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void WorldMapSwapMapsMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void WorldMapSwapMapsMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void WorldMapSwapMapsMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void WorldMapSwapMapsMessage::vf20(int,int,int,int)
{}
