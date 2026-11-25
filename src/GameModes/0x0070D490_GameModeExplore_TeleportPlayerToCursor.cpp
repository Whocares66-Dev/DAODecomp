#include "GameModeExplore.h"
#include "CCCreature.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "EffectsHolder.h"

struct __declspec(align(16)) Vec3f {
    float x;
    float y;
    float z;
};

class Hit {
public:
    float x;
    float y;
    float z;
};

// FUNCTION: 0x0070D490
void GameModeExplore::TeleportPlayerToCursor()
{
    if (!groundWalkable)
        return;
    Hit* hit = (Hit*)cursorHit;
    if (!hit)
        return;
    Vec3f pos;
    pos.x = hit->x;
    pos.y = hit->y;
    pos.z = hit->z;
    CCCreature* obj = g_clientExoApp->GetControlledCreature();
    if (!obj)
        return;
    CCArea* area = obj->Area();
    if (!area)
        return;
    ((EffectsHolder*)(SEffectsHolder*)obj)->RemoveSyncEffects();
    obj->syncAlign.SetRate(0.0f);
    obj->syncAlign.StopPartnerRate();
    obj->ReplayEffectAnimation(1);
    obj->SetPosition((Math::Vector4f*)&pos, false);
    obj->QueueJumpToLocation(&pos, area->CGameObject_data.Get(), 0, 0, 0);
}
