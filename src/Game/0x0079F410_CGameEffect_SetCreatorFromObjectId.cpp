#include "CGameEffect.h"
#include "CClientExoApp.h"
#include "CCAreaOfEffectObject.h"

// FUNCTION: 0x0079F410
void __cdecl CGameEffect::SetCreatorFromObjectId(CGameEffect* effect, int creatorId)
{
    CCObject* obj = g_clientExoApp->GetObjectById(creatorId);
    if (obj != 0) {
        if (obj->vf0C() != 0) {
            creatorId = reinterpret_cast<CCAreaOfEffectObject*>(obj->vf0C())->creatorId;
        }
    }
    effect->SetCreator(creatorId);
}
