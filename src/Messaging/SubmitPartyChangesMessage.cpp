// The original translation unit of the object 0x00775E90..0x0077FF60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "SubmitPartyChangesMessage.h"
#include "ECBase/ECString.h"
#include "ClearPartyPickerMessage.h"

Messages::ClassInfo SubmitPartyChangesMessage::s_classInfo = {-1, 0};

unsigned int SubmitPartyChangesMessage::GetType::s_guard;

// From src/Messaging/0x00775E90_SubmitPartyChangesMessage_InitType.cpp
// FUNCTION: 0x00775E90
void SubmitPartyChangesMessage::InitType()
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
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/Messaging/0x00775EF0_ClearPartyPickerMessage_InitType.cpp
// FUNCTION: 0x00775EF0
void ClearPartyPickerMessage::InitType()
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

// From src/Messaging/0x0077FE80_SubmitPartyChangesMessage_Clone.cpp
// FUNCTION: 0x0077FE80
void *SubmitPartyChangesMessage::Clone()
{
    return new SubmitPartyChangesMessage(*this);
}

// From src/Messaging/0x0077FEF0_SubmitPartyChangesMessage_GetName.cpp
// FUNCTION: 0x0077FEF0
void *SubmitPartyChangesMessage::GetName()
{
    static ECBase::ECString s_name(L"SubmitPartyChangesMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SubmitPartyChangesMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SubmitPartyChangesMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SubmitPartyChangesMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SubmitPartyChangesMessage::vf20(int, int, int, int)
{
}
