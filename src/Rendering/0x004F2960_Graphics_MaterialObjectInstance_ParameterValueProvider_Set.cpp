#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Matrix4x4f {
public:
    __m128 rows[4];
};
}

namespace Graphics {
namespace MaterialObjectInstance {
template <class T>
class ParameterAccessByValue;

template <class V, class A>
class ParameterValueProvider {
public:
    char pad0[0x10];
    V value;
    void Set(const V& v);
};
}
}

// FUNCTION: 0x004F2960
template <class V, class A>
void Graphics::MaterialObjectInstance::ParameterValueProvider<V, A>::Set(const V& v)
{
    value.rows[0] = v.rows[0];
    value.rows[1] = v.rows[1];
    value.rows[2] = v.rows[2];
    value.rows[3] = v.rows[3];
}

template void Graphics::MaterialObjectInstance::ParameterValueProvider<Math::Matrix4x4f, Graphics::MaterialObjectInstance::ParameterAccessByValue<Math::Matrix4x4f> >::Set(const Math::Matrix4x4f&);
