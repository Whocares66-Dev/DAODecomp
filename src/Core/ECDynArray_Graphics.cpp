// Bucket B ECDynArray instantiations for GraphicsStructures::Object (0x00546850..0x0054CB50).

#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Animation/BlendNode.h"
#include "Animation/ClipContribution.h"
#include "Animation/ModelAnimation.h"
#include "GraphicsStructures/ExportValue.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "ScriptVariableTable.h"
#include "VfxManager.h"

using ECBase::ECDynArray;

using ECBase::ECString;

typedef VfxManager::KeptEffect VisualEffectEntry;

typedef GraphicsStructures::ExportValue ExportValue;

// FUNCTION: 0x00546850 ECBase::ECDynArray<ExportValue>::GetSize
template unsigned int ECDynArray<ExportValue>::GetSize();

// FUNCTION: 0x00546870 ECBase::ECDynArray<ScriptVariable >::GetSize
template unsigned int ECBase::ECDynArray<ScriptVariable>::GetSize();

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

// FUNCTION: 0x0054B380 ECBase::ECDynArray<ECString>::FindOrAppend
template int ECBase::ECDynArray<ECString>::FindOrAppend(const ECString &);

// From src/Core/0x0054C810_ECBase_ECDynArray_ECDynArray.cpp
// GraphicsStructures::Object's clip key cursors (+0x18C; Object::Object 0x0054F990)
// FUNCTION: 0x0054C810 ECBase::ECDynArray<Animation::TrackCursor>::ECDynArray
template ECBase::ECDynArray<Animation::TrackCursor>::ECDynArray(unsigned int count);

// FUNCTION: 0x0054C8A0 ECBase::ECDynArray<GraphicsStructures::ExportValue>::ECDynArray
template ECBase::ECDynArray<GraphicsStructures::ExportValue>::ECDynArray(unsigned int);

// FUNCTION: 0x0054C960 ECBase::ECDynArray<GraphicsStructures::Object::ExportCopy>::ECDynArray
template ECBase::ECDynArray<GraphicsStructures::Object::ExportCopy>::ECDynArray(unsigned int);

// FUNCTION: 0x0054C9E0 ECBase::ECDynArray<Animation::BlendNode >::ECDynArray
template ECBase::ECDynArray<Animation::BlendNode>::ECDynArray(unsigned int);

// FUNCTION: 0x0054CAB0 ECBase::ECDynArray<Animation::ClipContribution >::ECDynArray
template ECBase::ECDynArray<Animation::ClipContribution>::ECDynArray(unsigned int);

// From src/Core/0x0054CB50_ECBase_ECDynArray_Clear.cpp
// GraphicsStructures::ObjectNodeEmitter::shapes (+0x4C4; Object::UnbindEmittersFromPhysics 0x0054E0C0)
// FUNCTION: 0x0054CB50 ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::Clear
template void ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::Clear(bool release);
