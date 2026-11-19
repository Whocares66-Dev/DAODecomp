#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Matrix4x4f {
    __m128 row[4];
    float* InverseRigid(float* out);
};
struct __declspec(align(16)) Matrix4x4fBuf {
    float v[16];
};
}

namespace Renderer {
struct ICameraInternal {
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
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void SetViewMatrix(float* matrix);
    int pad4[(0x70 - 4) / 4];
    Math::Matrix4x4f view;
    Math::Matrix4x4f cameraToWorld;
};
}

// FUNCTION: 0x00465960
void Renderer::ICameraInternal::SetViewMatrix(float* matrix)
{
    __m128* src = (__m128*)matrix;
    Math::Matrix4x4f* v = &view;
    v->row[0] = src[0];
    v->row[1] = src[1];
    v->row[2] = src[2];
    v->row[3] = src[3];
    Math::Matrix4x4fBuf inv;
    __m128* r = (__m128*)v->InverseRigid(inv.v);
    Math::Matrix4x4f* c = &cameraToWorld;
    c->row[0] = r[0];
    c->row[1] = r[1];
    c->row[2] = r[2];
    c->row[3] = r[3];
    GetPosition((float*)((char*)this + 0x10));
}
