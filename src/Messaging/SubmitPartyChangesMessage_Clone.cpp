// The original translation unit of the object 0x0077FE80..0x0077FF60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "SubmitPartyChangesMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SubmitPartyChangesMessage::s_classInfo = {-1, 0};

unsigned int SubmitPartyChangesMessage::GetType::s_guard;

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
