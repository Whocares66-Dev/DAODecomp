#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Physics/ISimulatableNode.h"  // verified class header (tools/adopt.py)
#include "FacialAnimation/IFaceAnimatableNode.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& s);
};
}

extern std::wstring g_emptyString;

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad0;
    T* b;
    T* e;
    static T s_default;
    int size() const {
        if (b == 0) return 0;
        return (int)(e - b);
    }
    T* at(unsigned i) {
        return (b != 0 && i < (unsigned)size()) ? b + i : &s_default;
    }
};
}

void* __cdecl operator_new(unsigned int size);

namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode() {}
};
}

namespace Physics {

}

namespace FacialAnimation {

}

namespace Graphics {

}

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
};
}
namespace Math {
class Sphere {
public:
    virtual ~Sphere() {}
    int pad0[3];
    float cx;
    float cy;
    float cz;
    int pad1[1];
    float radius;
    Sphere(const Math::Vector4f& c) { cx = c.x; cy = c.y; cz = c.z; radius = 0.0f; }
};
}

namespace GraphicsStructures {
class Object { public: int pad0[5]; std::wstring name; };
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNode() {}
    virtual void GetModelSpaceMatrix();
    virtual void GetWorldTranslation(float* pos4);
    virtual void GetWorldRotation(float* quat4);
    virtual void UpdateAndGetWorldTranslation(float* pos4);
    virtual void UpdateAndGetWorldRotation(float* quat4);
    virtual void EnsureTransformsUpdated();
    virtual void GetVertexStreamMask();
    virtual void GetLocalTranslation();
    virtual void GetBindMatrices(float* bind16, float* inverseBind16);
    virtual std::wstring* GetName();
    virtual void vf2C();
    virtual void vf30();
    virtual void GetKind();
    virtual void* GetExportValue(int id, unsigned char* found);
    virtual void SetRoom();
    virtual void vf40();
    virtual void UpdateWorldTransform();
    virtual void UpdateBindPose();
    virtual void ApplyMorph();
    virtual void BakeWorldPlacement();

    ECBase::ECDynArray<ObjectNode*> children;   // +0x10
    char pad1[0x154 - 0x1C];
    Object* owner;               // +0x154
    char pad2[0x164 - 0x158];
    Math::Sphere* boundSphere; // +0x164
    char pad3[0x179 - 0x168];
    unsigned char baked;       // +0x179
};
}

// FUNCTION: 0x0055E730
void GraphicsStructures::ObjectNode::BakeWorldPlacement()
{
    ObjectNode* __restrict self = this;
    float inv;
    Math::Vector4f p;
    Math::Vector4f c;
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 0.0f;
    p.w = 1.0f;
    self->GetWorldTranslation((float*)&p);

    inv = (p.w != 0.0f) ? 1.0f / p.w : 1.0f;
    c.x = inv * p.x;
    c.y = (volatile float&)p.y * inv;
    c.z = inv * p.z;
    c.w = 0.0f;

    if (self->boundSphere != 0) {
        delete self->boundSphere;
        self->boundSphere = 0;
    }

    Math::Sphere* mem = (Math::Sphere*)operator_new(0x30);
    if (mem != 0) {
        mem->Math::Sphere::Sphere(c);
    } else {
        mem = 0;
    }
    self->boundSphere = mem;

    int count = self->children.size();
    for (int i = 0; i < count; ++i) {
        ObjectNode** slot = ((unsigned)i < (unsigned)self->children.size()) ? ((ObjectNode**)(int)self->children.b + i) : &ECBase::ECDynArray<ObjectNode*>::s_default;
        (*slot)->BakeWorldPlacement();
    }

    self->baked = 1;
    self->owner->name = g_emptyString;
}
