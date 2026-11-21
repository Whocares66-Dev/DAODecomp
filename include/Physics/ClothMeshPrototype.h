#pragma once

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*) = 0;
};
}

namespace Physics {
class ClothMeshPrototype : public Graphics::IMemoryFootprint {
public:
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* extra);
private:
    char pad04[0x34];
};
}
