// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 4, only a name problem). Candidate matches bytes: Vec4 __declspec(align(16)) temporaries passed as const Vec4& to ShapePrototype(1, Vec4(0,0,0,1), Vec4(0,0,0,1)) in the init list; unkE0 at +0xe0 with base size 4. NAME: 0x0052D490 library name Physics::BoxShapePrototype::GetMemoryFootprint cannot be right for this class: it is slot 1 of Physics::SphereShapePrototype's vftable (0xAF6F70+8), and the skeleton names it Physics::SphereShapePrototype::GetMemoryFootprint (the Animation-style signature). Either the library name is wrong or the function is folded/shared with Box. The checker flags it as WRONG; please have the address library keeper check 0x52D490.
// Candidate for 0x005AF4C0 Physics::SphereShapePrototype::SphereShapePrototype.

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
    ShapePrototype(int kind, const Vec4& a, const Vec4& b);
    virtual void Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
};

class SphereShapePrototype : public Physics::ShapePrototype {
public:
    SphereShapePrototype();
    virtual ~SphereShapePrototype() {}
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void Clone();
    char pad0[0xe0 - 0x04];
    float unkE0;
};
}

// FUNCTION: 0x005AF4C0
Physics::SphereShapePrototype::SphereShapePrototype()
    : ShapePrototype(1, Vec4(0, 0, 0, 1), Vec4(0, 0, 0, 1))
{
    unkE0 = 1.0f;
}
