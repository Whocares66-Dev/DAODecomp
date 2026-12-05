// The original translation unit of the object 0x00729290..0x00729570 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "CloseStoreMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CloseStoreMessage::s_classInfo = {-1, 0};

unsigned int CloseStoreMessage::GetType::s_guard;

// From src/Messaging/0x00729290_CloseStoreMessage_GetType.cpp
// FUNCTION: 0x00729290
void *CloseStoreMessage::GetType()
{
    if ((CloseStoreMessage::GetType::s_guard & 1) == 0)
    {
        CloseStoreMessage::GetType::s_guard = CloseStoreMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007292C0_CloseStoreMessage_Clone.cpp
// FUNCTION: 0x007292C0
void *CloseStoreMessage::Clone()
{
    return new CloseStoreMessage(*this);
}

// From src/Messaging/0x00729330_CloseStoreMessage_InitType.cpp
// FUNCTION: 0x00729330
void CloseStoreMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00729350_CloseStoreMessage_GetName.cpp
// FUNCTION: 0x00729350
void *CloseStoreMessage::GetName()
{
    static ECBase::ECString s_name(L"CloseStoreMessage");
    return &s_name;
}
