#include <xmmintrin.h>

namespace Math {
class Sphere {
public:
    Sphere& operator=(const Sphere& other);
};
struct __declspec(align(16)) Row4f {
    float x, y, z, w;
};
class __declspec(align(16)) Matrix4x4f {
public:
    Row4f r0, r1, r2, r3;
    static void FromScale(Matrix4x4f* out, float* scale);
};
}

namespace Umbra {
class Object {
public:
    void set(int flag, bool on);
    void setObjectToCellMatrix(void* m);
};
}

namespace GraphicsStructures {
struct __declspec(align(16)) ScaleVec {
    float x, y, z;
};
class ObjectNodeTerrain {
public:
    char pad0[0x20];
    void** umbraBlock;
    char pad1[0x90 - 0x24];
    char pad2[0xc0 - 0x90];
    bool flag0c0;
    void SetTransform(void* transform);
};
}

// FUNCTION: 0x005B2130
void GraphicsStructures::ObjectNodeTerrain::SetTransform(void* transform)
{
    Math::Sphere* sph = (Math::Sphere*)((char*)this + 0x90);
    sph->operator=(*(Math::Sphere*)transform);
    flag0c0 = true;
    void** block = umbraBlock;
    if (block != 0) {
        Umbra::Object* obj = (Umbra::Object*)*block;
        obj->set(7, false);
        float* f = (float*)((char*)this + 0x90);
        Math::Matrix4x4f tmp;
        Math::Matrix4x4f scaled;
        GraphicsStructures::ScaleVec sc;
        sc.x = f[0x20 / 4];
        sc.y = f[0x20 / 4];
        sc.z = f[0x20 / 4];
        Math::Matrix4x4f::FromScale(&scaled, (float*)&sc);
        *(__m128*)&tmp.r0 = *(__m128*)&scaled.r0;
        *(__m128*)&tmp.r1 = *(__m128*)&scaled.r1;
        *(__m128*)&tmp.r2 = *(__m128*)&scaled.r2;
        *(__m128*)&tmp.r3 = *(__m128*)&scaled.r3;
        tmp.r3.x = f[0x10 / 4];
        tmp.r3.y = f[0x14 / 4];
        tmp.r3.z = f[0x18 / 4];
        Math::Matrix4x4f copy = tmp;
        obj->setObjectToCellMatrix(&copy);
    }
}
