#include <new>
#include "Graphics/IMemoryFootprint.h" // verified class header (tools/adopt.py)

namespace Graphics
{
}

namespace Physics
{
class JointPrototype : public Graphics::IMemoryFootprint
{
  public:
    JointPrototype();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~JointPrototype();
    JointPrototype *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

// FUNCTION: 0x004B6D00
Physics::JointPrototype *Physics::JointPrototype::ScalarDeletingDtor(unsigned flags)
{
    this->JointPrototype::~JointPrototype();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
