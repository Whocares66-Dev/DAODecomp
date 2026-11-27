#include "PRCContent.h"

// Next unique content identifier (PRCContent::s_nextId in the executable).
extern int DAT_00C2B2E4;

// FUNCTION: 0x004A98E0
PRCContent::PRCContent()
    : a58(0), a68(0), a78(false), a88(false), a98(false), aA8(ECBase::ECString())
{
    AddNamedMember(L"UniqueId", &a58);
    AddNamedMember(L"DirtyFlags", &a68);
    AddNamedMember(L"DetailsViewed", &a78);
    AddNamedMember(L"BioWareContent", &a88);
    AddNamedMember(L"MeetsRequirements", &a98);
    AddNamedMember(L"GameVersion", &aA8);
    a58.Set(DAT_00C2B2E4++);
    a68.Set(3);
    a78.Set(false);
}

// FUNCTION: 0x004A9D20
PRCContent::~PRCContent()
{
}
