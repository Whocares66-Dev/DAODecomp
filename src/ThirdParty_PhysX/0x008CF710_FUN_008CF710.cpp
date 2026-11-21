#include <new>
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)

namespace Graphics {

}

namespace Physics {
class C_RigidBody : public Graphics::IMemoryFootprint {
public:
    C_RigidBody();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_RigidBody();
    C_RigidBody* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CF710
Physics::C_RigidBody* Physics::C_RigidBody::ScalarDeletingDtor(unsigned flags)
{
    this->C_RigidBody::~C_RigidBody();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
