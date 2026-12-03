// The original translation unit of the object 0x0077B210..0x0077B300 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PerformAbilityMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

// From src/Messaging/0x0077B210_PerformAbilityMessage_Clone.cpp
// FUNCTION: 0x0077B210
void *PerformAbilityMessage::Clone()
{
    return new PerformAbilityMessage(*this);
}

// From src/Messaging/0x0077B290_PerformAbilityMessage_GetName.cpp
// FUNCTION: 0x0077B290
void *PerformAbilityMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformAbilityMessage");
    return &s_name;
}
