#include "PCH/GUIPCH.h"
#include "StoreChangedMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo StoreChangedMessage::s_classInfo = {-1, 0};
unsigned int StoreChangedMessage::GetType::s_guard;

// From src/Messaging/0x00729160_StoreChangedMessage_GetType.cpp
// FUNCTION: 0x00729160
void *StoreChangedMessage::GetType()
{
    if ((StoreChangedMessage::GetType::s_guard & 1) == 0)
    {
        StoreChangedMessage::GetType::s_guard = StoreChangedMessage::GetType::s_guard | 1;
        Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
    }
    return &s_classInfo;
}

// From src/Messaging/0x00729190_StoreChangedMessage_Clone.cpp
// FUNCTION: 0x00729190
void *StoreChangedMessage::Clone()
{
    return new StoreChangedMessage(*this);
}

// From src/Messaging/0x00729200_StoreChangedMessage_InitType.cpp
// FUNCTION: 0x00729200
void StoreChangedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
    }
}

// From src/Messaging/0x00729220_StoreChangedMessage_GetName.cpp
// FUNCTION: 0x00729220
void *StoreChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"StoreChangedMessage");
    return &s_name;
}
