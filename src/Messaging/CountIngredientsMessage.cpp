// The original translation unit of the object 0x00725B30..0x00725D40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "CountIngredientsMessage.h"
#include "ECBase/ECString.h"

#include "CraftItemMessage.h"
#include "Messages/DataStream.h"

Messages::ClassInfo CountIngredientsMessage::s_classInfo = {-1, 0};

unsigned int CountIngredientsMessage::GetType::s_guard;

// From src/Messaging/0x00725B30_CountIngredientsMessage_Create.cpp
// FUNCTION: 0x00725B30
void *CountIngredientsMessage::Create()
{
    return new CountIngredientsMessage();
}

// From src/Messaging/0x00725B90_CraftItemMessage_Create.cpp
// FUNCTION: 0x00725B90
void *CraftItemMessage::Create()
{
    return new CraftItemMessage();
}

// From src/Messaging/0x00725C10_CountIngredientsMessage_GetType.cpp
// FUNCTION: 0x00725C10
void *CountIngredientsMessage::GetType()
{
    if ((CountIngredientsMessage::GetType::s_guard & 1) == 0)
    {
        CountIngredientsMessage::GetType::s_guard = CountIngredientsMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00725C40_CountIngredientsMessage_Clone.cpp
// FUNCTION: 0x00725C40
void *CountIngredientsMessage::Clone()
{
    return new CountIngredientsMessage(*this);
}

// From src/Messaging/0x00725CB0_CountIngredientsMessage_InitType.cpp
// FUNCTION: 0x00725CB0
void CountIngredientsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00725CD0_CountIngredientsMessage_GetName.cpp
// FUNCTION: 0x00725CD0
void *CountIngredientsMessage::GetName()
{
    static ECBase::ECString s_name(L"CountIngredientsMessage");
    return &s_name;
}
