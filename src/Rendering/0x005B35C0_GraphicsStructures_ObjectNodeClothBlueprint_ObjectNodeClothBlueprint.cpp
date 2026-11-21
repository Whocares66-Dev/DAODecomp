// Candidate for 0x005B35C0 GraphicsStructures::ObjectNodeClothBlueprint::ObjectNodeClothBlueprint.

#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int stand_in[7];
};
}

namespace Graphics {

}

namespace GraphicsStructures {
class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    ObjectNodeBlueprint();
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    int pad[(0x130 - 4) / 4];
};

class ObjectNodeClothBlueprint : public GraphicsStructures::ObjectNodeBlueprint {
public:
    ObjectNodeClothBlueprint();
    virtual ~ObjectNodeClothBlueprint();
    virtual void* Instantiate(void** cursor, void* a2, void* owner, void* a4, void* a5, void* a6);
    virtual unsigned int GetNodeSize();
    std::wstring w130;
    std::wstring w14C;
    std::wstring w168;
    char b184;
    char pad185[3];
    int pad188[2];
    int i190;
};
}

// FUNCTION: 0x005B35C0
GraphicsStructures::ObjectNodeClothBlueprint::ObjectNodeClothBlueprint()
{
    this->b184 = 0;
    this->i190 = 0;
}
