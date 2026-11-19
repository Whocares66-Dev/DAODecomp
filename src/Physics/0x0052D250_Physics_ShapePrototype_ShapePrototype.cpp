namespace std {
class wstring {
public:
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

namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    virtual void Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    int unk4;
    std::wstring name8;
    int pad1[(0x74 - 0x8 - sizeof(std::wstring)) / 4];
    std::wstring name74;
};
}

// FUNCTION: 0x0052D250
Physics::ShapePrototype::~ShapePrototype()
{
}
