#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
#include <new>
namespace Math {
struct VectorUA4f { float x,y,z,w; VectorUA4f(const void* src); ~VectorUA4f() throw() {} };
struct Vector4f { float x,y,z,w; Vector4f& operator=(const Vector4f& rhs) throw() { __assume(this != 0); new (this) VectorUA4f(&rhs); return *this; } };
}
// FUNCTION: 0x0046BF90 std::_Copy_backward_opt<Math::Vector4f *,Math::Vector4f *>
void* g_0_0 = (void*)(Math::Vector4f*(*)(Math::Vector4f*,Math::Vector4f*,Math::Vector4f*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Math::Vector4f*,Math::Vector4f*>;
