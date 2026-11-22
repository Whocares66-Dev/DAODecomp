#include <windows.h>
// Keep string construction out of line, as in the original translation unit.
#define __forceinline __declspec(noinline)
#include "ECBase/ECString.h"
#undef __forceinline
#pragma auto_inline(off)

class String : public std::wstring {
public:
    long WideToLongSigned();
};

class CCObject {
public:
    bool OnAnimationEvent(void* event, bool skip);
};

class CCCreature : public CCObject {
public:
    int pad0[0xCF4 / 4];
    int field_0xCF4;

    bool OnAttachPointEvent(void* event);
    char* GetCastRecord();
    bool OnHideShowNodeEvent(void* event);
    bool OnAnimEventWeaponBlocked(void* event);
    bool OnAnimEventDecapitateVFX(void* event);
    void OnAnimEventAttackImpact(void* event);
    void OnAnimEventDeathblowDamage(void* event);
    bool OnDeathblowAttackEvent(void* event);
    bool OnAnimEventDeathblowDieMerge(void* event);
    bool OnEquipAnimationEvent(void* event);
    bool OnDecapitateEvent(void* event);
    void OnAttackImpactReactionEvent(void* event);
    void RaiseAbilityImpact(void* event);
    void DisableControllerCollision();
    void EnableControllerCollision();
    bool PlayAnimationEventSound(void* event);
    void ForwardAnimationEventToMovementController(void* event);

    bool OnAnimationEvent(int* param_1, bool param_2);
};

#pragma inline_depth(0)
// FUNCTION: 0x006C0BF0
bool CCCreature::OnAnimationEvent(int* param_1, bool param_2)
{
    if (!param_2)
    {
        bool bVar1 = false;
        switch (*param_1)
        {
        case 1:
            OnAnimEventAttackImpact(param_1);
            bVar1 = true;
            break;
        case 2:
            OnAttackImpactReactionEvent(param_1);
            bVar1 = true;
            break;
        case 7:
        {
            const wchar_t* s = (const wchar_t*)param_1[7];
            ((ECBase::ECString*)(GetCastRecord() + 0x20))->Assign(s);
            RaiseAbilityImpact(param_1);
            bVar1 = true;
            break;
        }
        case 0x1c:
            bVar1 = OnDecapitateEvent(param_1);
            break;
        case 0x1d:
            bVar1 = OnAnimEventDecapitateVFX(param_1);
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            bVar1 = OnEquipAnimationEvent(param_1);
            break;
        case 0x15:
            bVar1 = OnAnimEventWeaponBlocked(param_1);
            break;
        case 0x1e:
            OnAnimEventDeathblowDamage(param_1);
            bVar1 = true;
            break;
        case 0x1f:
            bVar1 = OnDeathblowAttackEvent(param_1);
            break;
        case 0x20:
            bVar1 = OnAnimEventDeathblowDieMerge(param_1);
            break;
        case 0x22:
        case 0x25:
            bVar1 = OnAttachPointEvent(param_1);
            break;
        case 0x23:
            DisableControllerCollision();
            bVar1 = true;
            break;
        case 0x24:
            EnableControllerCollision();
            bVar1 = true;
            break;
        case 8:
        {
            const wchar_t* s = (const wchar_t*)param_1[7];
            field_0xCF4 = static_cast<String&>(std::wstring(s)).WideToLongSigned();
            break;
        }
        case 0x27:
        case 0x28:
            bVar1 = OnHideShowNodeEvent(param_1);
            break;
        }
        PlayAnimationEventSound(param_1);
        ForwardAnimationEventToMovementController(param_1);
        if (!bVar1)
        {
            bVar1 = CCObject::OnAnimationEvent(param_1, false);
        }
        return bVar1;
    }
    PlayAnimationEventSound(param_1);
    return true;
}




