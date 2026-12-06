// Bucket B ECDynArray iterator/range instantiations for GraphicsStructures::Object (0x005484F0..0x00549A00).

#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "Animation/BlendNode.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "VfxManager.h"

using ECBase::ECDynArray;

typedef VfxManager::KeptEffect VisualEffectEntry;

// FUNCTION: 0x005484F0 ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule >::Begin
template GraphicsStructures::EmitterPhysicsBindRule *ECBase::ECDynArray<
    GraphicsStructures::EmitterPhysicsBindRule>::Begin();

// FUNCTION: 0x00548540 ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule >::End
template GraphicsStructures::EmitterPhysicsBindRule *ECBase::ECDynArray<
    GraphicsStructures::EmitterPhysicsBindRule>::End();

// FUNCTION: 0x00548C40 ECBase::ECDynArray::GetRange
template void ECBase::ECDynArray<VisualEffectEntry>::GetRange(VisualEffectEntry **, VisualEffectEntry **);

// FUNCTION: 0x00549A00 ECBase::ECDynArray<Animation::BlendNode>::Back
template Animation::BlendNode &ECDynArray<Animation::BlendNode>::Back();
