#include <new>
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)

namespace Graphics {

}

namespace Physics {
class C_LibraryPhysicsScenes : public Graphics::IMemoryFootprint {
public:
    C_LibraryPhysicsScenes();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_LibraryPhysicsScenes();
    C_LibraryPhysicsScenes* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CFC90
Physics::C_LibraryPhysicsScenes* Physics::C_LibraryPhysicsScenes::ScalarDeletingDtor(unsigned flags)
{
    this->C_LibraryPhysicsScenes::~C_LibraryPhysicsScenes();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
