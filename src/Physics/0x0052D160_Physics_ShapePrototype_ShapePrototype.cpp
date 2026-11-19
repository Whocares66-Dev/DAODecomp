namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad0[7];
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

struct Vec4f {
    float x;
    float y;
    float z;
    float w;
    Vec4f() {}
    Vec4f(const Vec4f& o) { x = o.x; y = o.y; z = o.z; w = o.w; }
};

struct Vec4Def {
    float x;
    float y;
    float z;
    float w;
    Vec4Def() { x = 0.0f; y = 0.0f; z = 0.0f; w = 1.0f; }
};

namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    ShapePrototype(int kind, const Vec4f& a, const Vec4f& b);
    virtual ShapePrototype* Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    int unk4;
    std::wstring name8;
    int pad1[3];
    Vec4f v30;
    Vec4f v40;
    Vec4Def v50;
    Vec4Def v60;
    bool b70;
    bool b71;
    int pad74[7];
    int pad90[16];
    int unkD0;
    int unkD4;
    float unkD8;
    bool unkDC;
};
}

// FUNCTION: 0x0052D160
Physics::ShapePrototype::ShapePrototype(int kind, const Vec4f& a, const Vec4f& b)
    : unk4(kind), v30(a), v40(b)
{
    b70 = true;
    b71 = false;
    ((std::wstring*)&pad74)->std::wstring::wstring();
    unkD8 = 0.0f;
    unkD0 = -1;
    unkD4 = 0;
    unkDC = true;
}
