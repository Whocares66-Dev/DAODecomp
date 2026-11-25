#include "CCCreature.h"
#include <xmmintrin.h>
#include "Pathfinding/World.h"  // verified class header (tools/adopt.py)

namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::~basic_string();
}

#include "Graphics/IBaseObject.h"
#include "AnimBaseWield.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CCArea.h"
#include "SoundEmitter.h"
#include "SEffectsHolder.h"

class GameModeController {
public:
    int GetGameMode();
};

extern CClientExoApp* g_clientExoApp;

int __cdecl rand();

__forceinline void UpdateSurfaceRow(CClientExoApp* app, CCArea* area, Math::Vector4f& local, unsigned char& surfaceRow)
{
    __declspec(align(16)) struct Location { Math::Vector4f pos; float x, y, z; int unk; int area; } location;
    Pathfinding::World* world = app->pathfindingWorld;
    location.x = 0; location.y = 0; location.z = 0;
    location.area = area->CGameObject_data.Get();
    *(__m128*)&location.pos = *(__m128*)&local;
    unsigned char cell = 0;
    if (world->GetCellData(&location, &cell, 0))
    {
        surfaceRow = cell;
    }
}

// FUNCTION: 0x006AA4D0
void CCCreature::UpdateSoundEmitters(float elapsed)
{
    float local_b4;
    __declspec(align(16)) Math::Vector4f local;
    __declspec(align(16)) Math::Vector4f buf;

    CClientExoApp* app = g_clientExoApp;
    local.x = position.x;
    local.y = position.y;
    local.z = position.z;

    GameModeController* gm = app->gameModeController;
    if (gm != 0)
    {
        int mode = gm->GetGameMode();
        if (mode == 4 || mode == 5)
        {
            if (static_cast<SEffectsHolder*>(this)->GetAnimation() != 0)
            {
                *(__m128*)&local = *(__m128*)((AnimBaseWield*)static_cast<SEffectsHolder*>(this)->GetAnimation())->GetPosition(&buf.x);
                CCArea* area = GetArea();
                if (area != 0)
                {
                    UpdateSurfaceRow(g_clientExoApp, area, local, surfaceSoundRow);
                    UpdateVegetationSound(&local.x);
                }
            }
        }
    }

    local_b4 = 0.9f;
    if (creatureAppearance != 0)
    {
        local_b4 = (float)(GetHeight(false) * 0.5);
    }
    local.z = (volatile float&)local.z + local_b4;
    soundEmitter.SetPosition(local);

    __declspec(align(16)) Math::Vector4f local2;
    local2.x = local.x;
    local2.y = local.y;
    local2.z = local.z;
    AnimBaseWield* wield = (AnimBaseWield*)static_cast<SEffectsHolder*>(this)->GetAnimation();
    if (wield != 0 && (wield->flags & 2) != 0)
    {
        Graphics::IBaseObject* w = wield->GetWeapon(3);
        if (w != 0)
        {
            // GetPlace (slot 13) returns its result through a hidden pointer; the exe reuses the scratch slot for it
            typedef Math::Vector4f* (__thiscall *GetPlaceFn)(Graphics::IBaseObject*, Math::Vector4f*);
            Math::Vector4f* pw = (*(GetPlaceFn**)w)[13](w, &buf);
            local2.NormalizedW(&pw->x);
        }
    }
    soundEmitter2.SetPosition(local2);

    local_b4 = updateTimer - elapsed;
    updateTimer = local_b4;
    if (local_b4 < 0.0f)
    {
        int r = rand() % 100;
        updateTimer = (float)r * 0.0020000000949949026 + 0.30000001192092896;
        CCArea* area = GetArea();
        if (area != 0)
        {
            if (CGameObject_data.Get() != g_clientExoApp->GetControlledCreatureId())
            {
                ECBase::ECString name;
                area->GetReverbPresetAtPoint(&local.x, &name);
                soundEmitter.SetReverbPresetName(name);
                soundEmitter2.SetReverbPresetName(name);
            }
        }
    }
}
