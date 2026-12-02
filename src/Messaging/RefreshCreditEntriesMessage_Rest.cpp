#include "RefreshCreditEntriesMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RefreshCreditEntriesMessage::s_classInfo = {-1, 0};
unsigned int RefreshCreditEntriesMessage::GetType::s_guard;

// From src/Messaging/0x00778790_RefreshCreditEntriesMessage_Create.cpp
// FUNCTION: 0x00778790
Messages::Message *RefreshCreditEntriesMessage::Create()
{
    return new RefreshCreditEntriesMessage();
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
