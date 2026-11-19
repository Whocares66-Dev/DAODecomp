// Candidate for 0x004F2940 Graphics::MaterialObjectInstance::ParameterValueProvider<Math::VectorUA4f,Graphics::MaterialObjectInstance::ParameterAccessByValue<Math::VectorUA4f>>::Set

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
class ParameterValueProvider {
public:
    int unk0;
    Math::VectorUA4f value;
    void Set(const void* src);
};
}
}

// FUNCTION: 0x004F2940
void Graphics::MaterialObjectInstance::ParameterValueProvider::Set(const void* src)
{
    value.Math::VectorUA4f::VectorUA4f(src);
}
