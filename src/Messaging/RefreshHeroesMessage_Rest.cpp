#include "RefreshHeroesMessage.h"
#include "ECBase/ECString.h"

// From src/Messaging/0x0077C2C0_RefreshHeroesMessage_Clone.cpp
// FUNCTION: 0x0077C2C0
void *RefreshHeroesMessage::Clone()
{
    return new RefreshHeroesMessage(*this);
}

// From src/Messaging/0x0077C330_RefreshHeroesMessage_GetName.cpp
// FUNCTION: 0x0077C330
void *RefreshHeroesMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshHeroesMessage");
    return &s_name;
}
