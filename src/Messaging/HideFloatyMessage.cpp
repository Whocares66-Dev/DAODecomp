#include "HideFloatyMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo HideFloatyMessage::s_classInfo = {-1, 0};
unsigned int HideFloatyMessage::GetType::s_guard;

// From src/Messaging/0x0077ECE0_HideFloatyMessage_Clone.cpp
// FUNCTION: 0x0077ECE0
void *HideFloatyMessage::Clone()
{
    return new HideFloatyMessage(*this);
}

// From src/Messaging/0x0077ED50_HideFloatyMessage_GetName.cpp
// FUNCTION: 0x0077ED50
void *HideFloatyMessage::GetName()
{
    static ECBase::ECString s_name(L"HideFloatyMessage");
    return &s_name;
}
