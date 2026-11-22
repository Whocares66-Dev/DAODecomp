// Avoid the Windows SDK's conflicting declarations of the VC8 intrinsics.
#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
// Supply the wide-pointer constructor missing from the companion string declaration.
#define cap cap; wstring(const wchar_t*)
#include "InputModes.h"  // verified class header (tools/adopt.py)
#undef cap
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)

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
        std::wstring name(L"Effect_DisableInput");
        static_cast<InputModes*>(InputModes::Get())->Pop(&name);
    }
    {
        std::wstring name(L"Effect_DisableMovement");
        static_cast<InputModes*>(InputModes::Get())->Pop(&name);
    }
    unsigned int flags = effects.GetEffectsFlags();
    if (flags & 0x80)
    {
        std::wstring name(L"Effect_DisableInput");
        static_cast<InputModes*>(InputModes::Get())->Push(&name);
    }
    if (flags & 1)
    {
        std::wstring name(L"Effect_DisableMovement");
        static_cast<InputModes*>(InputModes::Get())->Push(&name);
    }
}
