#include "PopGUIScreenMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PopGUIScreenMessage::s_classInfo = {-1, 0};
unsigned int PopGUIScreenMessage::GetType::s_guard;

// From src/Messaging/0x00606000_PopGUIScreenMessage_GetType.cpp
// FUNCTION: 0x00606000
void *PopGUIScreenMessage::GetType()
{
    if ((PopGUIScreenMessage::GetType::s_guard & 1) == 0)
    {
        PopGUIScreenMessage::GetType::s_guard = PopGUIScreenMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772F50_PopGUIScreenMessage_InitType.cpp
// FUNCTION: 0x00772F50
void PopGUIScreenMessage::InitType()
{
    if ((PopGUIScreenMessage::GetType::s_guard & 1) == 0)
    {
        PopGUIScreenMessage::GetType::s_guard = PopGUIScreenMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00777940_PopGUIScreenMessage_Create.cpp
// FUNCTION: 0x00777940
Messages::Message *PopGUIScreenMessage::Create()
{
    return new PopGUIScreenMessage();
}

// From src/Messaging/0x0077BCA0_PopGUIScreenMessage_Clone.cpp
// FUNCTION: 0x0077BCA0
void *PopGUIScreenMessage::Clone()
{
    return new PopGUIScreenMessage(*this);
}

// From src/Messaging/0x0077BD10_PopGUIScreenMessage_GetName.cpp
// FUNCTION: 0x0077BD10
void *PopGUIScreenMessage::GetName()
{
    static ECBase::ECString s_name(L"PopGUIScreenMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PopGUIScreenMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PopGUIScreenMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PopGUIScreenMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PopGUIScreenMessage::vf20(int,int,int,int)
{}
