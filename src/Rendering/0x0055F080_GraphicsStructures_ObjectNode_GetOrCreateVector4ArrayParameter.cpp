#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatableNode.h"  // verified class header (tools/adopt.py)
#include "Physics/ISimulatableNode.h"  // verified class header (tools/adopt.py)
namespace Math {
struct Vector4f {
    float x, y, z, w;
    static const Vector4f& Zero();
};
}

namespace std {
class wstring;
template<class T>
class vector {
    unsigned int unk0;
    T* first;
    T* last;
    T* end;
public:
    explicit vector(unsigned int count);
    void push_back(const T& value);
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

typedef std::vector<Math::Vector4f> Vector4Array;

namespace Graphics {
class MaterialObjectInstance {
public:
    Vector4Array* GetVector4ArrayParameter(const std::wstring& name);
    void SetVector4ArrayParameter(const std::wstring& name, const Vector4Array& value, bool byReference);
};


}
namespace Physics {

}
namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode();
    virtual void SetFaceFXTransform(const float*, const float*, int);
    virtual Vector4Array* GetOrCreateVector4ArrayParameter(const std::wstring& name) = 0;
};
}

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode,
                   public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
    char pad10[0x150 - 0x10];
    Graphics::MaterialObjectInstance* materialInstance;
public:
    virtual Vector4Array* GetOrCreateVector4ArrayParameter(const std::wstring& name);
};
}

// FUNCTION: 0x0055F080
Vector4Array* GraphicsStructures::ObjectNode::GetOrCreateVector4ArrayParameter(const std::wstring& name)
{
    if (!materialInstance)
        return 0;

    if (!materialInstance->GetVector4ArrayParameter(name)) {
        Vector4Array values(0);
        values.push_back(Math::Vector4f::Zero());
        materialInstance->SetVector4ArrayParameter(name, values, false);
    }
    return materialInstance->GetVector4ArrayParameter(name);
}
