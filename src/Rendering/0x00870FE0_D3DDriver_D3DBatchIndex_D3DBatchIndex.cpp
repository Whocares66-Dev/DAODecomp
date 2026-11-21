// Candidate for 0x00870FE0 D3DDriver::D3DBatchIndex::~D3DBatchIndex. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace General {
class Token {
public:
    virtual ~Token();
};
}

namespace Graphics {

}

namespace Graphics {
class Batch : public General::Token, public Graphics::IMemoryFootprint {
public:
    virtual ~Batch();
    int unk8;
};
}

namespace D3DDriver {
class D3DBatch : public Graphics::Batch {
public:
    virtual ~D3DBatch();
};
}

namespace D3DDriver {
class D3DBatchIndex : public D3DDriver::D3DBatch {
public:
    virtual ~D3DBatchIndex();
    virtual void GetMemoryFootprint(int* a, int* b);
    int unk70;
    int unk74;
    int unk78;
};
}

// FUNCTION: 0x00870FE0
D3DDriver::D3DBatchIndex::~D3DBatchIndex()
{
}
