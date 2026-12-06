#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/AgeMapKey.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"

using ECBase::ECDynArray;

typedef GraphicsStructures::EmitterAttachmentShape AttachmentShape;

template ECDynArray<AttachmentShape>::ECDynArray(unsigned int);

// FUNCTION: 0x005419A0 ECBase::ECDynArray<GraphicsStructures::AgeMapKey>::ECDynArray
template ECBase::ECDynArray<GraphicsStructures::AgeMapKey>::ECDynArray(unsigned int);

// FUNCTION: 0x00541AA0 ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape >::ResizeZeroFilled
template void ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::ResizeZeroFilled(unsigned int);
