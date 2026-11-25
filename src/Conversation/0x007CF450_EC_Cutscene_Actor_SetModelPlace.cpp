#include "CCArea.h"
#include "CutscenePlayer.h"
#include "AnimBase.h"
#include "CCCreature.h"
#include "Graphics/IBaseObject.h"
#include "CClientExoApp.h"
#include "SoundEmitter.h"
#include "SmartData/Attribute.h"
#include <windows.h>
#include "Pathfinding/World.h"




#include "CAppearance.h"



extern CClientExoApp* g_clientExoApp;


namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetModelPlace(Math::Vector4f* position, unsigned char storeBase);
    static __forceinline void SetModelPlaceImpl(Math::Vector4f* position, Actor* self, unsigned char storeBase);
    void* GetMappedCreature();

    char pad0[0x90];
    Math::Vector4f basePosition;
    char pad1[0xb0 - 0xa0];
    Math::Vector4f position;
    char pad2[0x150 - 0xc0];
    CutscenePlayer* player;
    Graphics::IBaseObject* model;
    char pad3[0x1c0 - 0x158];
    unsigned int mappedCreatureId;
    char pad4[0x1e0 - 0x1c4];
    AnimBase* assembledEntity;
    char pad5[0x3f0 - 0x1e4];
    SoundEmitter soundEmitter;
    char pad6[0x514 - 0x450];
    int lightSubsetCell;
};
}
}

__forceinline void EC::Cutscene::Actor::SetModelPlaceImpl(Math::Vector4f* arg, Actor* self, unsigned char storeBase)
{
    Math::Vector4f v;
    float* __restrict pos = (float*)arg;
    float local_54 = 0.0f;
    CClientExoApp* app = g_clientExoApp;
    CutscenePlayer* pl = self->player;
    CCArea* area = pl ? pl->area : 0;
    bool bVar6 = pl->lightOcclusion;
    bool bVar8 = false;
    int cell = -1;
    if (bVar6 && app && area) {
        struct { Math::Vector4f pos; float x, y, z, w; int area; } loc;
        loc.x = 0.0; loc.y = 0.0; loc.z = 0.0;
        loc.area = (int)area->CGameObject_data.Get();
        Pathfinding::World* w = app->pathfindingWorld;
        *(__m128*)&loc.pos = *(__m128*)pos;
        if (w && w->GetCellData(&loc, 0, &cell)) {
            bVar8 = cell != self->lightSubsetCell;
        }
    }
    if (self->mappedCreatureId != 0xffffffff) {
        if (app) {
            CCCreature* c = (CCCreature*)self->GetMappedCreature();
            if (c) {
                AnimBase* anim = c->GetAnimation();
                anim->SetPosition((Math::Vector4f*)pos);
                if (bVar6) {
                    c->SetLightSubsetIndex(cell);
                }
                CAppearance* ap = c->creatureAppearance;
                local_54 = 0.9f;
                if (ap) {
                    local_54 = ap->height * 0.5;
                }
            }
        }
    } else {
        if (self->model != 0) {
            self->model->SetPlaceXYZ((const float *)((Math::Vector4f*)pos));
            if (bVar6 && bVar8) {
                self->model->vfunction12(cell);
                self->lightSubsetCell = cell;
            }
        } else if (self->assembledEntity != 0) {
            self->assembledEntity->SetPosition((Math::Vector4f*)pos);
            if (bVar6 && bVar8 && self->assembledEntity->SetFlaggedMeshValue(cell))
                self->lightSubsetCell = cell;
        }
    }
LAB_end:
    v.x = pos[0];
    v.y = pos[1];
    v.z = pos[2] + local_54;
    if (Vector3::NotEquals((const Vector3*)&self->soundEmitter.position, (const Vector3*)&v)) {
        *(__m128*)&self->soundEmitter.position = *(__m128*)&v;
        self->soundEmitter.dirty = 1;
    }
    if (storeBase != 0) {
        *(__m128*)&self->basePosition = *(__m128*)pos;
    }
    *(__m128*)&self->position = *(__m128*)pos;
}

// FUNCTION: 0x007CF450
void EC::Cutscene::Actor::SetModelPlace(Math::Vector4f* arg, unsigned char storeBase)
{
    SetModelPlaceImpl(arg, this, storeBase);
}
