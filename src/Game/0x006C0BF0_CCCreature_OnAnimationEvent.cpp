#include "CCCreature.h"
#include "CastRecord.h"
#include "MovementAnimController.h"

// FUNCTION: 0x006C0BF0
bool CCCreature::OnAnimationEvent(void* animationEvent, bool skip)
{
    AnimEvent* event = static_cast<AnimEvent*>(animationEvent);
    if (!skip)
    {
        bool handled = false;
        switch (event->type)
        {
        case 1:
            OnAnimEventAttackImpact(event);
            handled = true;
            break;
        case 2:
            OnAttackImpactReactionEvent(event);
            handled = true;
            break;
        case 7:
        {
            const wchar_t* value = event->value;
            GetCastRecord()->eventName.Assign(value);
            RaiseAbilityImpact(static_cast<CScriptEvent*>(animationEvent));
            handled = true;
            break;
        }
        case 0x1c:
            handled = OnDecapitateEvent(event);
            break;
        case 0x1d:
            handled = OnAnimEventDecapitateVFX(event);
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            handled = OnEquipAnimationEvent(event);
            break;
        case 0x15:
            handled = OnAnimEventWeaponBlocked(event);
            break;
        case 0x1e:
            OnAnimEventDeathblowDamage(event);
            handled = true;
            break;
        case 0x1f:
            handled = OnDeathblowAttackEvent(event);
            break;
        case 0x20:
            handled = OnAnimEventDeathblowDieMerge(event);
            break;
        case 0x22:
        case 0x25:
            handled = OnAttachPointEvent(event);
            break;
        case 0x23:
            DisableControllerCollision();
            handled = true;
            break;
        case 0x24:
            EnableControllerCollision();
            handled = true;
            break;
        case 8:
        {
            const wchar_t* value = event->value;
            field_0xCF4 = ECBase::ECString(value).WideToLongSigned();
            break;
        }
        case 0x27:
        case 0x28:
            handled = OnHideShowNodeEvent(event);
            break;
        }
        PlayAnimationEventSound(event);
        ForwardAnimationEventToMovementController(event);
        if (!handled)
        {
            handled = CCObject::OnAnimationEvent(event, false);
        }
        return handled;
    }
    PlayAnimationEventSound(event);
    return true;
}




