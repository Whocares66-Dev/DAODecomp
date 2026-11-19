namespace Math {
class VectorUA4f {
public:
    float x;
    float y;
    float z;
    float w;
    VectorUA4f(const void* src);
};
}

namespace Graphics {
namespace MaterialObjectInstance {
template <class T>
class ParameterAccessByValue {
public:
    ~ParameterAccessByValue();
};

template <class V, class A>
class ParameterValueProvider : public A {
public:
    ParameterValueProvider(const void* src);
    virtual ~ParameterValueProvider() {}
    V value;
};
}
}

// FUNCTION: 0x004F28E0
template <class V, class A>
Graphics::MaterialObjectInstance::ParameterValueProvider<V, A>::ParameterValueProvider(const void* src)
    : value(src)
{
}

template Graphics::MaterialObjectInstance::ParameterValueProvider<Math::VectorUA4f, Graphics::MaterialObjectInstance::ParameterAccessByValue<Math::VectorUA4f> >::ParameterValueProvider(const void*);
