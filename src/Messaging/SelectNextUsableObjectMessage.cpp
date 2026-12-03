#include "SelectNextUsableObjectMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectNextUsableObjectMessage::s_classInfo = {-1, 0};
unsigned int SelectNextUsableObjectMessage::GetType::s_guard;

// From src/Messaging/0x00772940_SelectNextUsableObjectMessage_GetType.cpp
// FUNCTION: 0x00772940
void *SelectNextUsableObjectMessage::GetType()
{
    if ((SelectNextUsableObjectMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextUsableObjectMessage::GetType::s_guard = SelectNextUsableObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772980_SelectNextUsableObjectMessage_InitType.cpp
// FUNCTION: 0x00772980
void SelectNextUsableObjectMessage::InitType()
{
    if ((SelectNextUsableObjectMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextUsableObjectMessage::GetType::s_guard = SelectNextUsableObjectMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00777460_SelectNextUsableObjectMessage_Create.cpp
// FUNCTION: 0x00777460
void *SelectNextUsableObjectMessage::Create()
{
    return new SelectNextUsableObjectMessage();
}

// From src/Messaging/0x0077B680_SelectNextUsableObjectMessage_Clone.cpp
// FUNCTION: 0x0077B680
void *SelectNextUsableObjectMessage::Clone()
{
    return new SelectNextUsableObjectMessage(*this);
}

// From src/Messaging/0x0077B6F0_SelectNextUsableObjectMessage_GetName.cpp
// FUNCTION: 0x0077B6F0
void *SelectNextUsableObjectMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectNextUsableObjectMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectNextUsableObjectMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectNextUsableObjectMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectNextUsableObjectMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectNextUsableObjectMessage::vf20(int,int,int,int)
{}
