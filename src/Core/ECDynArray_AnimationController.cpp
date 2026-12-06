#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "Animation/BlendNode.h"

namespace GraphicsStructures
{
class ObjectNodeCrust;

} // namespace GraphicsStructures

using ECBase::ECDynArray;

// FUNCTION: 0x00544C60 ECBase::ECDynArray<Animation::BlendNode>::At
template void *ECDynArray<Animation::BlendNode>::At(unsigned int);

// FUNCTION: 0x00544CB0 ECBase::ECDynArray<GraphicsStructures::ObjectNodeCrust* >::At
template void *ECBase::ECDynArray<GraphicsStructures::ObjectNodeCrust *>::At(unsigned int);
