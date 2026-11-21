#include <new>
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)

namespace Graphics {

}

namespace Physics {
class C_Geometry : public Graphics::IMemoryFootprint {
public:
    C_Geometry();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_Geometry();
    C_Geometry* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CF280
Physics::C_Geometry* Physics::C_Geometry::ScalarDeletingDtor(unsigned flags)
{
    this->C_Geometry::~C_Geometry();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
