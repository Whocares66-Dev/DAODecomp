#include <xmmintrin.h>

__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
};

inline float DistSq(const Vec4& p, const Vec4& q) {
    Vec4 d;
    *(__m128*)&d = _mm_sub_ps(*(__m128*)&p, *(__m128*)&q);
    return d.y * d.y + d.x * d.x + d.z * d.z;
}

class CameraSource {
public:
    virtual void vf00();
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
    virtual void vf38(float* out);
};

class Stub {
public:
    CameraSource* GetDword_0xC0();
};

class GraphicsDevice {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void* vf24();
};

extern GraphicsDevice* g_graphics;

class World {
public:
    static int CompareHitsByCameraDistance(Vec4* a, Vec4* b);
};

// FUNCTION: 0x0070B1A0
int World::CompareHitsByCameraDistance(Vec4* a, Vec4* b)
{
    void* g = g_graphics->vf24();
    CameraSource* src = reinterpret_cast<Stub*>(g)->GetDword_0xC0();
    if (src != 0) {
        Vec4 cam = { 0.0f, 0.0f, 0.0f };
        src->vf38(&cam.x);
        float d1 = DistSq(*a, cam);
        float d2 = DistSq(*b, cam);
        if (d1 < d2) {
            return -1;
        }
        if (d2 < d1) {
            return 1;
        }
    }
    return 0;
}
