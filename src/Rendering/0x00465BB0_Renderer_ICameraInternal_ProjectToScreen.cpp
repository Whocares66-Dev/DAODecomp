namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
    Vector4f* NormalizeW();
};
struct Matrix4x4f {
    float m[16];
    static Vector4f* __cdecl MultiplyVector4(float* out, float* matrix, float* v);
};
}

namespace Renderer {
struct Viewport {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual int GetWidth();
    virtual int GetHeight();
};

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
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void ProjectToScreenInt(float* world, int* x, int* y, char* inFront);
    virtual void ProjectToScreen(float* world, float* x, float* y, char* inFront);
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
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void BuildProjection();
    Viewport* viewport;
    int pad8[(0x30 - 8) / 4];
    unsigned char projectionDirty;
    unsigned char pad31[0x40 - 0x31];
    Math::Matrix4x4f projection;
    Math::Matrix4x4f view;
};
}

// FUNCTION: 0x00465BB0
void Renderer::ICameraInternal::ProjectToScreen(float* world, float* x, float* y, char* inFront)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    int tmp[4];
    Math::Vector4f* r = Math::Matrix4x4f::MultiplyVector4((float*)tmp, view.m, world);
    if (&v != r) {
        v = *r;
    }
    if (projectionDirty != 0) {
        BuildProjection();
        projectionDirty = 0;
    }
    r = Math::Matrix4x4f::MultiplyVector4((float*)tmp, projection.m, &v.x);
    if (&v != r) {
        v = *r;
    }
    float zero = 0.0f;
    int front = (v.z >= zero);
    *inFront = (char)front;
    v.NormalizeW();
    int w = viewport->GetWidth();
    double dw = w;
    *x = (v.x * 0.5 + 0.5) * dw;
    int h = viewport->GetHeight();
    double dh = h;
    *y = (0.5 - v.y * 0.5) * dh;
}
