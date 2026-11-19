namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad0[6];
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
    Vec4f() { x = 0.0f; y = 0.0f; z = 0.0f; w = 1.0f; }
};

namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    ShapePrototype();
    virtual ShapePrototype* Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    int unk4;
    std::wstring name8;
    int pad1[(0x30 - 0x8 - sizeof(std::wstring)) / 4];
    Vec4f v30;
    Vec4f v40;
    Vec4f v50;
    Vec4f v60;
    int pad2;
    int pad74[6];
};
}

// FUNCTION: 0x0081B330
Physics::ShapePrototype::ShapePrototype()
{
    ((std::wstring*)&pad74)->std::wstring::wstring();
}
