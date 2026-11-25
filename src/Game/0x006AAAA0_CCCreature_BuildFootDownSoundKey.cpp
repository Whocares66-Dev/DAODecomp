// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
// Candidate for 0x006AAAA0 CCCreature::BuildFootDownSoundKey.

#include "CCCreature.h"
#include "ECBase/ECString.h"
#include "CAppearance.h"

namespace Audio {
unsigned char __cdecl ShouldPlayMovementSound(CCCreature* creature);  // 0x007C4A80
}

// FUNCTION: 0x006AAAA0
bool CCCreature::BuildFootDownSoundKey(void* event, void* key)
{
    if (!Audio::ShouldPlayMovementSound(this) ||
        (IsControlled() && appearance->GetAppearanceType() == 0xc && unk954 > 0.0f))
    {
        return false;
    }
    int st = movementController.state;
    unk958 = (unsigned char)st;
    int found = 0;
    wchar_t* text = *(wchar_t**)((char*)event + 0x1c);
    ECBase::ECString s(text);
    if (s.Find(L"|Scuff", 0) != -1)
        found = 1;
    int* k = (int*)key;
    k[0] = 5;
    unsigned int row = GetSurfaceSoundRow();
    k[1] = row;
    // The relative-offset form preserves the original register allocation.
    char* materialEnd = (char*)this + field950;
    k[2] = materialEnd - (char*)this;
    k[3] = found;
    return true;
}
