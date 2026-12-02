#include "RefreshBalanceAndEntitlementsMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RefreshBalanceAndEntitlementsMessage::s_classInfo = {-1, 0};
unsigned int RefreshBalanceAndEntitlementsMessage::GetType::s_guard;

// From
// src/Messaging/0x004B24F0_RefreshBalanceAndEntitlementsMessage_GetType.cpp
// FUNCTION: 0x004B24F0
void *RefreshBalanceAndEntitlementsMessage::GetType()
{
    static int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        RefreshBalanceAndEntitlementsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &RefreshBalanceAndEntitlementsMessage::s_classInfo;
}

// From
// src/Messaging/0x004B2520_RefreshBalanceAndEntitlementsMessage_InitType.cpp
// FUNCTION: 0x004B2520
void RefreshBalanceAndEntitlementsMessage::InitType()
{
    if ((RefreshBalanceAndEntitlementsMessage::GetType::s_guard & 1) == 0)
    {
        RefreshBalanceAndEntitlementsMessage::GetType::s_guard =
            RefreshBalanceAndEntitlementsMessage::GetType::s_guard | 1;
        RefreshBalanceAndEntitlementsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x004B2EF0_RefreshBalanceAndEntitlementsMessage_Create.cpp
// FUNCTION: 0x004B2EF0
void *RefreshBalanceAndEntitlementsMessage::Create()
{
    RefreshBalanceAndEntitlementsMessage *p = new RefreshBalanceAndEntitlementsMessage();
    return p;
}

// From src/Messaging/0x004B3410_RefreshBalanceAndEntitlementsMessage_Clone.cpp
// FUNCTION: 0x004B3410
void *RefreshBalanceAndEntitlementsMessage::Clone()
{
    RefreshBalanceAndEntitlementsMessage *p = new RefreshBalanceAndEntitlementsMessage(*this);
    return p;
}

// From
// src/Messaging/0x004B3480_RefreshBalanceAndEntitlementsMessage_GetName.cpp
// FUNCTION: 0x004B3480
void *RefreshBalanceAndEntitlementsMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshBalanceAndEntitlementsMessage");
    return &s_name;
}
