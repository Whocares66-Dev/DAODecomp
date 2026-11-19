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

// FUNCTION: 0x004F2950
template <class V, class A>
void Graphics::MaterialObjectInstance::ParameterValueProvider<V, A>::Set(const V& v)
{
    value = v;
}

template void Graphics::MaterialObjectInstance::ParameterValueProvider<float, Graphics::MaterialObjectInstance::ParameterAccessByValue<float>>::Set(const float&);
