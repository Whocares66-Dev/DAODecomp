#include <windows.h>

void* operator_new(unsigned int size);

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};

namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    ShapePrototype(int a, const Vec4& b, const Vec4& c);
    virtual void* Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    void CopyCommonFieldsTo(void* dest);
    int pad0[0x37];
};

class SphereShapePrototype : public Physics::ShapePrototype {
public:
    SphereShapePrototype(float radius);
    virtual ~SphereShapePrototype() {}
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void* Clone();
    float unkE0;
    int unkE4[2];
    int unkEC;
};
}

// FUNCTION: 0x0081BA70
void* Physics::SphereShapePrototype::Clone()
{
    Physics::SphereShapePrototype* dest = new Physics::SphereShapePrototype(0.0f);
    CopyCommonFieldsTo(dest);
    dest->unkE0 = this->unkE0;
    return dest;
}
