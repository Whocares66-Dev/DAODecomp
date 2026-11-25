// Candidate for 0x006BC420 CCCreature::RefreshHandItemStealth.

#include "AnimBase.h"
#include "AnimModelLods.h"
#include "GraphicsStructures/Object.h"
#include "CCCreature.h"

// FUNCTION: 0x006BC420
void CCCreature::RefreshHandItemStealth()
{
    if (handItemStealthDirty != 0)
    {
        if (isInParty.Get())
        {
            if (stealthMode != 0)
            {
                ForEachHandSlotItem((void*)&CCCreature::ApplyHandItemStealth);
                handItemStealthDirty = 0;
                return;
            }
            ForEachHandSlotItem((void*)&CCCreature::ClearHandItemStealth);
            handItemStealthDirty = 0;
            return;
        }
        AnimBase* anim = GetAnimation();
        if (anim != 0)
        {
            Graphics::IBaseObject* p = anim->modelLods->currentModel;
            if (p != 0)
            {
                GraphicsStructures::Object* obj = static_cast<GraphicsStructures::Object*>(p);
                if (obj != 0 && obj->physicsObject != 0)
                {
                    ApplyShownInRoomFlag();
                    handItemStealthDirty = 0;
                }
            }
        }
    }
}
