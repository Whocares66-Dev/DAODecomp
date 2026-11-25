#include "GraphicsStructures/Array.h"
#include "Math/Vector4f.h"

// The address library: GraphicsStructures::Array<GraphicsStructures::Array<?>>::~Array; the 12-byte elements are
// destroyed by Array<?>::~Array 0x0053E370 (Array<Array<Math::Vector4f>> has SetCapacity 0x005735F0).
// FUNCTION: 0x00573250
template<> GraphicsStructures::Array<GraphicsStructures::Array<Math::Vector4f> >::~Array()
{
    if (data) {
        delete[] data;
    }
}
