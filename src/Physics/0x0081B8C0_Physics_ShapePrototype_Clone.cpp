// Candidate for 0x0081B8C0 Physics::ShapePrototype::Clone.
#include <new>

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

void* operator_new(unsigned int size);

namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    ShapePrototype();
    virtual ShapePrototype* Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    void CopyCommonFieldsTo(void* dest);
    int unk4;
    std::wstring name8;
    int pad1[(0x74 - 0x8 - sizeof(std::wstring)) / 4];
    std::wstring name74;
    int pad2[(0xe0 - 0x74 - sizeof(std::wstring)) / 4];
};
}

// FUNCTION: 0x0081B8C0
Physics::ShapePrototype* Physics::ShapePrototype::Clone()
{
    Physics::ShapePrototype* dest = new Physics::ShapePrototype();
    CopyCommonFieldsTo(dest);
    return dest;
}
