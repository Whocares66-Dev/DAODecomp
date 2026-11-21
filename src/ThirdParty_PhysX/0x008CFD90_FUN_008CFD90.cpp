#include <new>
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)

namespace Graphics {

}

namespace Physics {
class C_LibraryGeometries : public Graphics::IMemoryFootprint {
public:
    C_LibraryGeometries();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_LibraryGeometries();
    C_LibraryGeometries* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CFD90
Physics::C_LibraryGeometries* Physics::C_LibraryGeometries::ScalarDeletingDtor(unsigned flags)
{
    this->C_LibraryGeometries::~C_LibraryGeometries();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
