// Candidate for 0x006B6E60 CCCreature::RemoveFromArea.

#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CCArea.h"
#include "CAmbientDialogManager.h"
#include "MovementPath.h"

// FUNCTION: 0x006B6E60
void CCCreature::RemoveFromArea()
{
    unsigned int id = CGameObject_data.Get();
    CAmbientDialogManager::Get()->Clear(id, false, 1);
    MovementPath* mp = Movement();
    if (mp != 0)
    {
        mp->Clear();
    }
    CCArea* area = GetArea();
    if (area != 0)
    {
        area->RemoveFromCreatureTree(this);
        ForScript_ClearAllCommands(true, false);
    }
    Math::Vector4f p;
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 0.0f;
    ReattachAreasOfEffect(&p, -1);
    for (unsigned int i = 0; i < ownedAreasOfEffect.InlineSize(); ++i)
    {
        CCObject* o = (CCObject*)g_clientExoApp->GetAreaOfEffectObjectById(ownedAreasOfEffect[i]);
        if (o != 0)
        {
            o->RemoveFromArea();
        }
    }
    DestroyPhysicsController();
    SetEquippedItemsEffectsActive(false);
    CCObject::RemoveFromArea();
    ResetRootMotion();
}
