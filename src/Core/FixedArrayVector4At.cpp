#include "PCH/CorePCH.h"
#include "FixedArray.h"
#include "Math/Vector4f.h"

// From src/Core/0x0074BF90_ECBase_ECStaticArray_At.cpp
// FUNCTION: 0x0074BF90 FixedArray<Math::Vector4f>::At
template <> Math::Vector4f *FixedArray<Math::Vector4f>::At(unsigned int index) const
{
    if (index >= count)
        return &s_default;
    return static_cast<Math::Vector4f *>(data) + index;
}
extern __declspec(selectany) Math::Vector4f *(FixedArray<Math::Vector4f>::*const g_vector4ArrayAt)(unsigned int) const =
    &FixedArray<Math::Vector4f>::At;
