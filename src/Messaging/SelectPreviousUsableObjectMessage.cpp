#include "SelectPreviousUsableObjectMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectPreviousUsableObjectMessage::s_classInfo = {-1, 0};
unsigned int SelectPreviousUsableObjectMessage::GetType::s_guard;

// From src/Messaging/0x007729E0_SelectPreviousUsableObjectMessage_GetType.cpp
// FUNCTION: 0x007729E0
void *SelectPreviousUsableObjectMessage::GetType()
{
    if ((SelectPreviousUsableObjectMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousUsableObjectMessage::GetType::s_guard = SelectPreviousUsableObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772A20_SelectPreviousUsableObjectMessage_InitType.cpp
// FUNCTION: 0x00772A20
void SelectPreviousUsableObjectMessage::InitType()
{
    if ((SelectPreviousUsableObjectMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousUsableObjectMessage::GetType::s_guard = SelectPreviousUsableObjectMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007774C0_SelectPreviousUsableObjectMessage_Create.cpp
// FUNCTION: 0x007774C0
void *SelectPreviousUsableObjectMessage::Create()
{
    return new SelectPreviousUsableObjectMessage();
}

// From src/Messaging/0x0077B760_SelectPreviousUsableObjectMessage_Clone.cpp
// FUNCTION: 0x0077B760
void *SelectPreviousUsableObjectMessage::Clone()
{
    return new SelectPreviousUsableObjectMessage(*this);
}

// From src/Messaging/0x0077B7D0_SelectPreviousUsableObjectMessage_GetName.cpp
// FUNCTION: 0x0077B7D0
void *SelectPreviousUsableObjectMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPreviousUsableObjectMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectPreviousUsableObjectMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectPreviousUsableObjectMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPreviousUsableObjectMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPreviousUsableObjectMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectPreviousUsableObjectMessage::vf20(int,int,int,int)
{}
