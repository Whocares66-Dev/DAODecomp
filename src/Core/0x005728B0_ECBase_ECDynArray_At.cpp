#include "GraphicsStructures/Array.h"
#include "Math/Vector4f.h"

// Not an ECDynArray member: the element block is read at +0, unchecked, as GraphicsStructures::Array keeps it
// (Object::FindTriggerVertexNearSegment 0x00543910 calls it on an Array<Math::Vector4f> whose size it reads at +4).
// FUNCTION: 0x005728B0
template<> Math::Vector4f& GraphicsStructures::Array<Math::Vector4f>::operator[](unsigned int index)
{
    return data[index];
}
