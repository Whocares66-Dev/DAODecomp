#include "CountIngredientsMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CountIngredientsMessage::s_classInfo = {-1, 0};
unsigned int CountIngredientsMessage::GetType::s_guard;

// From src/Messaging/0x00725B30_CountIngredientsMessage_Create.cpp
// FUNCTION: 0x00725B30
void *CountIngredientsMessage::Create()
{
    return new CountIngredientsMessage();
}

// From src/Messaging/0x00725C10_CountIngredientsMessage_GetType.cpp
// FUNCTION: 0x00725C10
void *CountIngredientsMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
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
