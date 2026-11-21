#include <memory>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {

struct Vector4f : VectorUA4f { Vector4f(const Vector4f& other) : VectorUA4f(&other) {} };
}
// FUNCTION: 0x0046BBC0 std::_Uninit_copy<Math::Vector4f *,Math::Vector4f *>
template Math::Vector4f* std::_Uninit_copy(Math::Vector4f*, Math::Vector4f*, Math::Vector4f*, std::allocator<Math::Vector4f>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
