// Bucket B ECDynArray ctor/Clear instantiations for GraphicsStructures::Object (0x0054C810..0x0054CB50).

#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "Animation/BlendNode.h"
#include "Animation/ClipContribution.h"
#include "Animation/ModelAnimation.h"
#include "GraphicsStructures/ExportValue.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"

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
