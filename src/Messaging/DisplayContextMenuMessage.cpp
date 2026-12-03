#include "DisplayContextMenuMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo DisplayContextMenuMessage::s_classInfo = {-1, 0};
unsigned int DisplayContextMenuMessage::GetType::s_guard;

void FUN_00AD8230();

// From src/Messaging/0x007739F0_DisplayContextMenuMessage_GetType.cpp
// FUNCTION: 0x007739F0
void *DisplayContextMenuMessage::GetType()
{
    if ((DisplayContextMenuMessage::GetType::s_guard & 1) == 0)
    {
        DisplayContextMenuMessage::GetType::s_guard = DisplayContextMenuMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773A30_DisplayContextMenuMessage_InitType.cpp
// FUNCTION: 0x00773A30
void DisplayContextMenuMessage::InitType()
{
    if ((DisplayContextMenuMessage::GetType::s_guard & 1) == 0)
    {
        DisplayContextMenuMessage::GetType::s_guard = DisplayContextMenuMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007784D0_DisplayContextMenuMessage_Create.cpp
// FUNCTION: 0x007784D0
DisplayContextMenuMessage *DisplayContextMenuMessage::Create()
{
    return new DisplayContextMenuMessage();
}

// From src/Messaging/0x0077CE30_DisplayContextMenuMessage_Clone.cpp
// FUNCTION: 0x0077CE30
void *DisplayContextMenuMessage::Clone()
{
    return new DisplayContextMenuMessage(*this);
}

// From src/Messaging/0x0077CEA0_DisplayContextMenuMessage_GetName.cpp
// FUNCTION: 0x0077CEA0
void *DisplayContextMenuMessage::GetName()
{
    static ECBase::ECString s_name(L"DisplayContextMenuMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisplayContextMenuMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisplayContextMenuMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisplayContextMenuMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisplayContextMenuMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DisplayContextMenuMessage::vf20(int,int,int,int)
{}
