extern "C" void __cdecl _invalid_parameter_noinfo();
#include <xmmintrin.h>
inline void* operator new(unsigned int, void* p) throw() { return p; }

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    Vector4f(bool unitW);
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    float* GetRestRotation();
};
}

namespace GraphicsStructures {
class ObjectNode;
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* m_first;
    T* m_last;
    T* m_end;
    static T s_default;
    __forceinline unsigned size() const { return m_first == 0 ? 0 : (unsigned)(m_last-m_first); }
    __forceinline T& at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(m_first+i);
    }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return at(i);
        return s_default;
    }
};
}

struct Vector3 {
    float x;
    float y;
    float z;
    float w;
    Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
    static const Vector3& Zero() {
        static Vector3 s_vector(0.0f, 0.0f, 0.0f);
        return s_vector;
    }
};

namespace GraphicsStructures {
class ObjectNode {
public:
    char pad0[0x10];
    ECBase::ECDynArray<ObjectNode*> children;
    char pad1[0xe0 - 0x20];
    Math::Vector4f localRotation;   // +0xe0
    Math::Vector4f faceRotation;    // +0xf0
    char pad2[0x120 - 0x100];
    Vector3 unk120;               // +0x120
    Vector3 unk130;               // +0x130
    char pad3[0x174 - 0x140];
    ObjectNodeBlueprint* blueprint;           // +0x174
    void ResetToRestPose();
};
}

// FUNCTION: 0x0055E160
void GraphicsStructures::ObjectNode::ResetToRestPose()
{
    *(__m128*)&unk120 = *(const __m128*)&Vector3::Zero();
    *(__m128*)&unk130 = *(const __m128*)&Vector3::Zero();
    struct { int a, b, c, d; } storage;
    Math::Vector4f* local = new (&storage) Math::Vector4f(true);
    faceRotation.x = local->x;
    faceRotation.y = local->y;
    faceRotation.z = local->z;
    faceRotation.w = local->w;
    float* q = blueprint->GetRestRotation();
    localRotation.x = q[0];
    localRotation.y = q[1];
    localRotation.z = q[2];
    localRotation.w = q[3];
    unsigned count = children.size();
    for (unsigned i=0; i<count; ++i) children[i]->ResetToRestPose();
}
