namespace Math {
class VectorUA4f {
public:
    float x;
    float y;
    float z;
    float w;
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    ECDynArray<T>& operator=(const ECDynArray<T>& other);
};
}

namespace Graphics {
namespace MaterialObjectInstance {
template <class T>
class ParameterAccessByValue;

template <class V, class A>
class ParameterValueProvider {
public:
    void Set(const V& value);
    int pad0;
    V value;
};
}
}

// FUNCTION: 0x004F3D30
template <class V, class A>
void Graphics::MaterialObjectInstance::ParameterValueProvider<V, A>::Set(const V& v)
{
    value = v;
}

template void Graphics::MaterialObjectInstance::ParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f>, Graphics::MaterialObjectInstance::ParameterAccessByValue<ECBase::ECDynArray<Math::VectorUA4f>>>::Set(const ECBase::ECDynArray<Math::VectorUA4f>&);
