#include <new>
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)

namespace Graphics {

}

namespace Physics {
class C_Vertices : public Graphics::IMemoryFootprint {
public:
    C_Vertices();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_Vertices();
    C_Vertices* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CEE50
Physics::C_Vertices* Physics::C_Vertices::ScalarDeletingDtor(unsigned flags)
{
    this->C_Vertices::~C_Vertices();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
