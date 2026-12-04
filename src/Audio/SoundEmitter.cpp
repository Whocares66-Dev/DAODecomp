// The original translation unit of the object 0x0069F5E0..0x0069F6A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "SoundEmitter.h"
#include "Math/Vector3f.h"
#include "SoundEventInstance.h"
#include "SoundManager.h"
#include "Quaternion.h"
#include "Graphics/ISceneInstance.h"
#include "AnimBase.h"
#include "AnimBaseVFX.h"
#include "Animation/KeyedEntryList.h"
#include "CAppearance.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "GraphicsStructures/Object.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "ECBase/ECString.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GdaTables.h"
#include "Math/Vector4f.h"
#include "Multithreading/ScopedLock.h"
#include "Math/Float4.h"
#include <windows.h>
#include "ECBase/ECDynArray.h"
#include "AnimBaseWield.h"
#include "AnimBaseHead.h"
#include "AnimBaseParts.h"
#include "CRules.h"
#include "ECResMan/ResMan.h"
#include "LodManager.h"
#include "Map.h"
#include "Resources.h"
#include "Gff4/StructReader.h"
#include "FacialAnimation/IFaceAnimatable.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "Physics/PhysicsObject.h"
#include "dao_vc8_intrin.h"
#include "Animation/AnimationManager.h"
#include "Animation/AnimationTree.h"
#include "Graphics/MaterialStateOverride.h"
#include "AnimTbi.h"
#include "TintBlock.h"
#include "AnimBase/TreeClipCache.h"
#include <new>
#include "CommandParameterBlock.h"

extern ECBase::ECString g_emptyString;

extern CRules *g_rules;

extern const unsigned int DAT_00AF046C;

// FUNCTION: 0x0069F5E0
void SoundEmitter::SetPosition(const Math::Vector4f *pos)
{
    if (Vector3::NotEquals(reinterpret_cast<const Vector3 *>(&position), reinterpret_cast<const Vector3 *>(pos)))
    {
        position.v = pos->v;
        dirty = 1;
    }
}

// From src/Animation/0x0069F620_AnimBase_SetWeightRequest.cpp
// FUNCTION: 0x0069F620
void AnimBase::SetWeightRequest(int slot, int mode, float value, float blend)
{
    weightRequests.SetRequest(slot, mode, value, blend);
}

// FUNCTION: 0x0069F670
CommandParameterBlock::CommandParameterBlock()
{
    speed = 1.0f;
    animationId = 0;
    playFlag = 0;
    animationType = 1;
}
