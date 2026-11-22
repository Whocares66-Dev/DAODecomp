// Candidate for 0x006A6230 CCCreature::OnAnimEventAttackImpact.

#define __forceinline __declspec(noinline) inline
#define throw(...)
#include "ECBase/ECString.h"
#undef throw
#undef __forceinline
class CCCreature {
public:
    char pad0[0x120];
    void* GetMainHandAttackRecord();
    void* GetOffHandAttackRecord();
    void RaiseAttackImpact(void* swing, void* impact);
    void OnAnimEventAttackImpact(void* event);
};

#pragma inline_depth(0)
#pragma strict_gs_check(on)
// FUNCTION: 0x006A6230
void CCCreature::OnAnimEventAttackImpact(void* event)
{
    bool useMain = true;
    if (event != 0)
    {
        std::wstring s(*(const wchar_t**)((char*)event + 0x1c));
        if (((ECBase::ECString*)&s)->Find(L"Left", 0) != -1)
            useMain = false;
    }
    void* impact;
    if (useMain)
        impact = GetMainHandAttackRecord();
    else
        impact = GetOffHandAttackRecord();
    RaiseAttackImpact(event, impact);
}



