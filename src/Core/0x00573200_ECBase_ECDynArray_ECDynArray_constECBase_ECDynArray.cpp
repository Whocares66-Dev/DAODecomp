#include "GraphicsStructures/Array.h"
#include "Math/Point4f.h"

// The address library: GraphicsStructures::Array<Math::Point4f>::Array(const Array&): zeroes the element block, then
// Array<Math::Point4f>::operator= 0x005728C0.
// FUNCTION: 0x00573200
template<> GraphicsStructures::Array<Math::Point4f>::Array(const Array& other)
    : data(0)
{
    operator=(other);
}
