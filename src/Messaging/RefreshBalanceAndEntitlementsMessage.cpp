// The original translation unit of the object 0x004B24F0..0x004B2540 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "RefreshBalanceAndEntitlementsMessage.h"
#include "ECBase/ECString.h"

// From
// src/Messaging/0x004B24F0_RefreshBalanceAndEntitlementsMessage_GetType.cpp
// FUNCTION: 0x004B24F0
void *RefreshBalanceAndEntitlementsMessage::GetType()
{
    if ((RefreshBalanceAndEntitlementsMessage::GetType::s_guard & 1) == 0)
    {
        RefreshBalanceAndEntitlementsMessage::GetType::s_guard =
            RefreshBalanceAndEntitlementsMessage::GetType::s_guard | 1;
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
