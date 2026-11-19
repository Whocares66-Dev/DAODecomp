#include <xmmintrin.h>

namespace Math {
__declspec(align(16)) struct Matrix4x4f {
    float m[16];
    Matrix4x4f() {}
    __forceinline Matrix4x4f& operator=(const Matrix4x4f& o) {
        *(__m128*)&m[0] = *(const __m128*)&o.m[0];
        *(__m128*)&m[4] = *(const __m128*)&o.m[4];
        *(__m128*)&m[8] = *(const __m128*)&o.m[8];
        *(__m128*)&m[12] = *(const __m128*)&o.m[12];
        return *this;
    }
    Matrix4x4f* InverseRigid(Matrix4x4f* out);
    static Matrix4x4f* Multiply(Matrix4x4f* out, Matrix4x4f* a, Matrix4x4f* b);
    static void FromQuaternion(Matrix4x4f* out, float* q);
    static void FromTranslation(Matrix4x4f* out, float* t);
};
}

namespace Renderer {
class ICameraInternal {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void GetPosition(float* out);
    float unk10[4];
    int pad20[(0x80 - 0x20) / 4];
    Math::Matrix4x4f view;
    Math::Matrix4x4f cameraToWorld;
    void SetPositionOrientation(float* position, float* rotation);
};
}

// FUNCTION: 0x00465880
void Renderer::ICameraInternal::SetPositionOrientation(float* position, float* rotation)
{
    float negPos[4];
    Math::Matrix4x4f trans;
    Math::Matrix4x4f rot;
    Math::Matrix4x4f prod;
    negPos[0] = -position[0];
    negPos[1] = -position[1];
    negPos[2] = -position[2];
    Math::Matrix4x4f::FromTranslation(&trans, negPos);
    Math::Matrix4x4f::FromQuaternion(&rot, rotation);
    Math::Matrix4x4f* m = Math::Matrix4x4f::Multiply(&prod, &rot, &trans);
    view = *m;
    Math::Matrix4x4f* r = view.InverseRigid(&prod);
    cameraToWorld = *r;
    GetPosition(unk10);
}
