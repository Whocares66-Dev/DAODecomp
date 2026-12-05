#include "PCH/GUIPCH.h"
#include "RefreshCreditEntriesMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RefreshCreditEntriesMessage::s_classInfo = {-1, 0};

unsigned int RefreshCreditEntriesMessage::GetType::s_guard;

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
