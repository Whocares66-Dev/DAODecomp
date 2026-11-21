#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
void __cdecl operator delete(void*);

namespace Graphics {

}

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    virtual ~JointPrototype();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
};

class SphericalJointPrototype : public JointPrototype {
public:
    virtual ~SphericalJointPrototype() {}
    virtual void GetMemoryFootprint(int* size, int* other);
    virtual void CreateJoint();
    virtual void Clone();
    SphericalJointPrototype* ScalarDelete(unsigned char flags);
};
}

// FUNCTION: 0x00832AF0
Physics::SphericalJointPrototype* Physics::SphericalJointPrototype::ScalarDelete(unsigned char flags)
{
    this->SphericalJointPrototype::~SphericalJointPrototype();
    if (flags & 1)
        operator delete(this);
    return this;
}
