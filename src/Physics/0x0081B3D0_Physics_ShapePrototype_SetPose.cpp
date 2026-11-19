// Candidate for 0x0081B3D0 Physics::ShapePrototype::SetPose.

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

struct IntVec4 {
    int x, y, z, w;
};

struct Vec4 {
    float x, y, z, w;
};

namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    virtual void Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    void SetPose(const IntVec4& a, const Vec4& b);
    int pad0[0x13];
    IntVec4 pose;
    Vec4 pose2;
    volatile unsigned char flag;
};
}

// FUNCTION: 0x0081B3D0
void Physics::ShapePrototype::SetPose(const IntVec4& a, const Vec4& b)
{
    if (&pose != &a) {
        pose = a;
    }
    pose2.x = b.x;
    pose2.y = b.y;
    pose2.z = b.z;
    pose2.w = b.w;
    flag = 1;
}
