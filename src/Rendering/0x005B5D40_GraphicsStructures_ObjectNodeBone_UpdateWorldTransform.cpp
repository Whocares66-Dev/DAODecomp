#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Matrix4x4f {
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    static Matrix4x4f* Multiply(Matrix4x4f* out, const Matrix4x4f* a, const Matrix4x4f* b);
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    virtual ~ObjectNode() {}
    virtual void UpdateWorldTransform(int a, int b, int c);
    int pad0[0x24];
    Math::Matrix4x4f modelSpaceMatrix;  // +0xA0
    int pad1[0x28];
    Math::Matrix4x4f unk180;            // +0x180
    Math::Matrix4x4f unk1C0;            // +0x1C0
};

class ObjectNodeBone : public ObjectNode {
public:
    virtual void UpdateWorldTransform(int a, int b, int c);
};
}

// FUNCTION: 0x005B5D40
void GraphicsStructures::ObjectNodeBone::UpdateWorldTransform(int a, int b, int c)
{
    ObjectNode::UpdateWorldTransform(a, b, c);
    Math::Matrix4x4f tmp;
    Math::Matrix4x4f* p = Math::Matrix4x4f::Multiply(&tmp, &this->modelSpaceMatrix, &this->unk180);
    _mm_store_ps(&this->unk1C0.m00, _mm_load_ps(&p->m00));
    _mm_store_ps(&this->unk1C0.m10, _mm_load_ps(&p->m10));
    _mm_store_ps(&this->unk1C0.m20, _mm_load_ps(&p->m20));
    _mm_store_ps(&this->unk1C0.m30, _mm_load_ps(&p->m30));
}
