// The original translation unit of the object 0x007C4970..0x007C4C30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "AI.h"
#include "CCCreature.h"
#include "GameModes.h"
#include "CameraControllerExplore.h"
#include "GameModeController.h"
#include "CClientExoApp.h"
#include "EffectMatcherVector.h"
#include "CCObject.h"
#include "CCArea.h"
#include "CCModule.h"
#include "Gff4/BlockRef.h"
#include "EffectsHolder.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "EffectList.h"
#include "CGameEffect.h"

#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"
#include "EffectsManager.h"
#include "MovementPath.h"
#include <stddef.h>

namespace
{
typedef EffectsHolder StdLayoutClass0;

typedef char StdOffset0_notify[offsetof(StdLayoutClass0, notify) == 0x4 ? 1 : -1];

typedef char StdOffset0_immediate[offsetof(StdLayoutClass0, immediate) == 0x5 ? 1 : -1];

} // namespace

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
