#include <algorithm>
#include <new>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {

struct Vector4f : VectorUA4f {
    Vector4f& operator=(const Vector4f& o) { this->VectorUA4f::VectorUA4f(&o); return *this; }
};
}
// FUNCTION: 0x0046BD80 std::_Copy_opt<Math::Vector4f*,Math::Vector4f*>
void* g_0 = (void*)(Math::Vector4f*(*)(Math::Vector4f*,Math::Vector4f*,Math::Vector4f*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<Math::Vector4f*,Math::Vector4f*>;



