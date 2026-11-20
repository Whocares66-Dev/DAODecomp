#include <xmmintrin.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Math {
struct __declspec(align(16)) Matrix4x4f {
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    static Matrix4x4f* Multiply(Matrix4x4f* out, const Matrix4x4f* a, const Matrix4x4f* b);
    void* InverseScaled(void* out, void* scale);
};
struct __declspec(align(16)) Vector3f {
    float x, y, z;
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* At(unsigned int index) {
        if (first != 0) {
            if (index < size()) {
                return &(*this)[index];
            }
        }
        return &s_default;
    }
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T* first;
    T* last;
    static T s_default;
};
}

namespace GraphicsStructures {
class ObjectNode;

struct Dependency {
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void Update();
};

class ObjectNode {
public:
    virtual ~ObjectNode();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void UpdateWorldTransform(void* a, void* b, void* c);
    int pad0[1];
    ECBase::ECDynArray<ObjectNode*> children;   // +0x14
    int pad1[(0x20 - 0x1C) / 4];
    int unk20[4];              // +0x20
    int pad2[(0x60 - 0x30) / 4];
    Math::Matrix4x4f worldMatrix;      // +0x60
    Math::Matrix4x4f modelSpaceMatrix; // +0xA0
    int pad3[(0x154 - 0xE0) / 4];
    void* owner;               // +0x154
    int pad4[(0x180 - 0x158) / 4];
};

class ObjectNodeEmitterTarget : public ObjectNode {
public:
    virtual void UpdateWorldTransform(void* a, void* b, void* c);
    Dependency* followDependency;  // +0x180
    __forceinline void UpdateChildren(unsigned count, Math::Vector3f* sc, Math::Matrix4x4f* inv, Math::Matrix4x4f* prod) {
        for (unsigned i = 0; i < count; i++) {
            GraphicsStructures::ObjectNode* child = *children.At(i);
            void** slot = (*(void***)child) + 17;
            void* pv = worldMatrix.InverseScaled(inv, sc);
            Math::Matrix4x4f* m = Math::Matrix4x4f::Multiply(prod, &modelSpaceMatrix, (Math::Matrix4x4f*)pv);
            typedef void (__thiscall *Uwt)(void*, void*, void*, void*);
            ((Uwt)(*slot))(child, &worldMatrix, unk20, m);
        }
    }
};
}

// FUNCTION: 0x00568F70
void GraphicsStructures::ObjectNodeEmitterTarget::UpdateWorldTransform(void* a, void* b, void* c)
{
    Math::Matrix4x4f inv;
    Math::Matrix4x4f prod;
    if (followDependency != 0) {
        followDependency->Update();
        typedef float (__thiscall *Vf)(void*);
        Math::Vector3f sc;
        float s = ((Vf)(*(void***)owner)[56])(owner);
        sc.x = s;
        sc.y = s;
        sc.z = s;
        UpdateChildren(children.size(), &sc, &inv, &prod);
    } else {
        ObjectNode::UpdateWorldTransform(a, b, c);
    }
}
