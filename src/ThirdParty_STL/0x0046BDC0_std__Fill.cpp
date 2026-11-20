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
struct VectorUA4f {
    float x, y, z, w;
    VectorUA4f(const void* src);
    ~VectorUA4f() throw() {}
};
struct Vector4f {
    float x, y, z, w;
    Vector4f& operator=(const Vector4f& other) throw() {
        __assume(this != 0);
        new (this) VectorUA4f(&other);
        return *this;
    }
};
}
// FUNCTION: 0x0046BDC0 std::_Fill<Math::Vector4f*>
void* g_0_0 = (void*)(void(*)(Math::Vector4f*, Math::Vector4f*, const Math::Vector4f&))&std::_Fill<Math::Vector4f*, Math::Vector4f>;
