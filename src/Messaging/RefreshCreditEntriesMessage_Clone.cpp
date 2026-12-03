// The original translation unit of the object 0x0077E260..0x0077E340 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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
