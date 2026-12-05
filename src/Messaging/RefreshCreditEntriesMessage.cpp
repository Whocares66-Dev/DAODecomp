// The original translation unit of the object 0x0064CA70..0x0077E340 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "RefreshCreditEntriesMessage.h"
#include "ECBase/ECString.h"
#include "ShowCreditsMessage.h"

Messages::ClassInfo RefreshCreditEntriesMessage::s_classInfo = {-1, 0};

unsigned int RefreshCreditEntriesMessage::GetType::s_guard;

// From src/Messaging/0x0064CA70_RefreshCreditEntriesMessage_GetType.cpp
// FUNCTION: 0x0064CA70
void *RefreshCreditEntriesMessage::GetType()
{
    if ((RefreshCreditEntriesMessage::GetType::s_guard & 1) == 0)
    {
        RefreshCreditEntriesMessage::GetType::s_guard = RefreshCreditEntriesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0064CAB0_ShowCreditsMessage_GetType.cpp
// FUNCTION: 0x0064CAB0
void *ShowCreditsMessage::GetType()
{
    if ((ShowCreditsMessage::GetType::s_guard & 1) == 0)
    {
        ShowCreditsMessage::GetType::s_guard = ShowCreditsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0077E260_RefreshCreditEntriesMessage_Clone.cpp
// FUNCTION: 0x0077E260
void *RefreshCreditEntriesMessage::Clone()
{
    return new RefreshCreditEntriesMessage(*this);
}

// From src/Messaging/0x0077E2D0_RefreshCreditEntriesMessage_GetName.cpp
// FUNCTION: 0x0077E2D0
void *RefreshCreditEntriesMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshCreditEntriesMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RefreshCreditEntriesMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshCreditEntriesMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshCreditEntriesMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RefreshCreditEntriesMessage::vf20(int, int, int, int)
{
}
