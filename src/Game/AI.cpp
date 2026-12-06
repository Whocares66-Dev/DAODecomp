// The original translation unit of the object 0x007C4970..0x007C4C30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "PCH/GamePCH.h"
#include "AI.h"
#include "GameModes.h"
#include "CameraControllerExplore.h"
#include "GameModeController.h"
#include "CClientExoApp.h"
#include "CCArea.h"
#include "MovementPath.h"
#include "EC/ChunkManager.h"

extern CClientOptions *g_ClientOptions;

namespace Audio
{
unsigned char __cdecl ShouldPlayMovementSound(CCCreature *creature);
}

namespace Lod
{
// FUNCTION: 0x007C4970
unsigned char IsModelLevelAtMost2OrNull(CCObject *object)
{
    if (object && object->GetModelLodLevel() > 2)
        return 0;
    return 1;
}

// FUNCTION: 0x007C4990
unsigned char IsModelLevelAtMost2(void *object)
{
    return static_cast<CCObject *>(object)->GetModelLodLevel() <= 2;
}

} // namespace Lod

// FUNCTION: 0x007C49B0
int __cdecl AI::AdjustAILevelForBand(void *creature, int baseLevel)
{
    int level = baseLevel;
    CCCreature *c = static_cast<CCCreature *>(creature);
    int r = c->IsDead();
    if (r == 0)
    {
        int s = static_cast<SEffectsHolder *>(c)->GetModelLodLevel();
        switch (s)
        {
        case 0:
            level = level + 2;
            break;
        case 2:
            level = level + 1;
            break;
        }
    }
    else
    {
        level = level - 1;
    }
    int u = ((level <= 0) - 1) & level;
    if (u >= 4)
    {
        u = 4;
    }
    return u;
}

// FUNCTION: 0x007C4A10
float __cdecl GameModes::DistanceToFocus2D(void *position)
{
    float result = 0.0f;
    if (g_clientExoApp != 0)
    {
        GameModeController *gm = g_clientExoApp->gameModeController;
        if (gm != 0)
        {
            CameraControllerExplore *cam = gm->cameraController;
            if (cam != 0)
            {
                result = Math::Vector4f::Distance2D(static_cast<const Math::Vector4f *>(position),
                                                    &reinterpret_cast<const Math::Vector4f &>(cam->GetFocus()));
            }
        }
    }
    return result;
}

// From src/Game/0x007C4A60_EffectsHolder_ShouldStartEffectVisual.cpp
// FUNCTION: 0x007C4A60
unsigned char __cdecl EffectsHolder::ShouldStartEffectVisual(void *effect, void *target)
{
    if (static_cast<CGameEffect *>(effect)->durationType == 1)
    {
        int r = static_cast<SEffectsHolder *>(target)->GetModelLodLevel();
        if (r > 2)
        {
            return 0;
        }
    }
    return 1;
}

// From src/Audio/0x007C4A80_Audio_ShouldPlayMovementSound.cpp
// FUNCTION: 0x007C4A80
unsigned char __cdecl Audio::ShouldPlayMovementSound(CCCreature *creature)
{
    int iVar1;

    if (creature->movementSoundMaterial == 0xd0ed12a || creature->movementSoundMaterial == -0x31f5ac98)
    {
        iVar1 = static_cast<SEffectsHolder *>(creature)->GetModelLodLevel();
        if (iVar1 == 3)
        {
            if (g_clientExoApp == 0 || (g_clientExoApp->GetGameMode() != 5 && g_clientExoApp->GetGameMode() != 4))
            {
                return 0;
            }
        }
    }
    return 1;
}

// From src/Game/0x007C4AE0_IsObjectNearCameraFocus.cpp
// FUNCTION: 0x007C4AE0
bool __cdecl IsObjectNearCameraFocus(CCObject *obj)
{
    bool result = false;
    if (obj->visible == result)
    {
        goto done;
    }
    if (obj->GetCreature() != 0 && obj->GetCreature()->modelOnScreen == result)
    {
        goto done;
    }
    {
        CCArea *area = g_clientExoApp->GetControlledCreatureArea();
        if (area != 0 && area->chunkManager_658 != 0)
        {
            struct FocusPoint
            {
                float x, y, z, w;
            } v;
            *(__m128 *)&v = area->chunkManager_658->streamPoint.v;
            float d = Math::Vector4f::DistanceSquaredXY((float *)&v, &obj->position.x);
            result = d < 2500.0f;
        }
    }
done:
    return result;
}

__declspec(align(16)) struct AlignedVec4
{
    float x;
    float y;
    float z;
    float w;
};

// FUNCTION: 0x007C4B80
bool MovementPath::IsGoalFarFromCameraFocus(void *movementPath)
{
    MovementPath *p = (MovementPath *)movementPath;
    if (p->parameters->modelLodLevel > 2)
    {
        AlignedVec4 pos;
        pos.x = p->goalPosition.x;
        pos.y = p->goalPosition.y;
        pos.z = p->goalPosition.z;
        float d = GameModes::DistanceToFocus2D(&pos);
        if (d > 29.0)
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x007C4BD0
int CClientOptions::GetCorpseLimit()
{
    int iVar2 = 0;
    int v = g_ClientOptions->graphicsDetailLevel.Get();
    switch (v)
    {
    case 0:
        iVar2 = 5;
        break;
    case 1:
        iVar2 = 10;
        break;
    case 2:
        iVar2 = 15;
        break;
    case 3:
        iVar2 = 20;
        break;
    }
    return iVar2;
}
