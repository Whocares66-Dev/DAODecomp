#include <new>
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)

namespace Graphics {

}

namespace Physics {
class C_LibraryPhysicsModels : public Graphics::IMemoryFootprint {
public:
    C_LibraryPhysicsModels();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_LibraryPhysicsModels();
    C_LibraryPhysicsModels* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CF870
Physics::C_LibraryPhysicsModels* Physics::C_LibraryPhysicsModels::ScalarDeletingDtor(unsigned flags)
{
    this->C_LibraryPhysicsModels::~C_LibraryPhysicsModels();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
