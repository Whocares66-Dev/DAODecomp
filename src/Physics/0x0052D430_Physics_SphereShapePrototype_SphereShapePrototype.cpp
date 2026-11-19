// best attempt, score 4 (0 = match), Claude Haiku 5.5: Bytes match (0 differ), score 4 only from a name: the address-library name for 0x0052D490 is Physics::BoxShapePrototype::GetMemoryFootprint, but it is the vftable slot 1 (+0x4) of Physics::SphereShapePrototype (0xAF6F70+8). NAME: 0x0052D490 Physics::BoxShapePrototype::GetMemoryFootprint cannot be right as the only name because it sits in SphereShapePrototype's vtable; likely a folded identical function shared by Box and Sphere. Candidate uses Physics::SphereShapePrototype::GetMemoryFootprint(int*,int*) as an override. Key shape: __declspec(align(16)) struct Vec4 temporaries passed as const& to ShapePrototype(1, Vec4(0,0,0,1), Vec4(0,0,0,1)) in the init list gave the frame and 91 bytes exactly.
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
    virtual void Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    int pad0[0x37];
};

class SphereShapePrototype : public Physics::ShapePrototype {
public:
    SphereShapePrototype(float radius);
    virtual ~SphereShapePrototype() {}
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void Clone();
    float radius;
};
}

// FUNCTION: 0x0052D430
Physics::SphereShapePrototype::SphereShapePrototype(float r)
    : Physics::ShapePrototype(1, Vec4(0.0f, 0.0f, 0.0f, 1.0f), Vec4(0.0f, 0.0f, 0.0f, 1.0f))
{
    this->radius = r;
}
