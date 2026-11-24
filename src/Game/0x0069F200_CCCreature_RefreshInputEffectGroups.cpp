// Avoid the Windows SDK's conflicting declarations of the VC8 intrinsics.
#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
// Supply the wide-pointer constructor missing from the companion string declaration.
#include "InputModes.h"  // verified class header (tools/adopt.py)
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void PushInputMode(const ECBase::ECString& name)
{
    static_cast<InputModes*>(InputModes::Get())->Push(&name);
}
__forceinline void PopInputMode(const ECBase::ECString& name)
{
    static_cast<InputModes*>(InputModes::Get())->Pop(name);
}


class CCCreature {
public:
    int pad0[0x70 / 4];
    EffectsHolder effects;  // 0x070
    void RefreshInputEffectGroups();
};

// FUNCTION: 0x0069F200
void CCCreature::RefreshInputEffectGroups()
{
    {
        PopInputMode(L"Effect_DisableInput");
    }
    {
        PopInputMode(L"Effect_DisableMovement");
    }
    unsigned int flags = effects.GetEffectsFlags();
    if (flags & 0x80)
    {
        PushInputMode(L"Effect_DisableInput");
    }
    if (flags & 1)
    {
        PushInputMode(L"Effect_DisableMovement");
    }
}
