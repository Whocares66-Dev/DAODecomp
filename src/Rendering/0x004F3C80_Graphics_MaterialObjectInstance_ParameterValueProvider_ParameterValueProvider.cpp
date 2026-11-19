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
    ECDynArray(const ECDynArray& source);
    ~ECDynArray();
    int pad0[4];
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
    ParameterValueProvider(const V& v);
    virtual ~ParameterValueProvider() {}
    virtual void Set(const V& value);
    V value;
};
}
}

// FUNCTION: 0x004F3C80
template <class V, class A>
Graphics::MaterialObjectInstance::ParameterValueProvider<V, A>::ParameterValueProvider(const V& v)
    : value(v)
{
}

template class Graphics::MaterialObjectInstance::ParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f>, Graphics::MaterialObjectInstance::ParameterAccessByValue<ECBase::ECDynArray<Math::VectorUA4f>>>;
