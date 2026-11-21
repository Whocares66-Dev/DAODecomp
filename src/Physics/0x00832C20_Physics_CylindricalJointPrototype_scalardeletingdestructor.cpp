#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
void __cdecl operator delete(void*);

namespace Graphics {

}

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
};

class CylindricalJointPrototype : public JointPrototype {
public:
    virtual ~CylindricalJointPrototype() {}
    virtual void CreateJoint();
    virtual void Clone();
    CylindricalJointPrototype* ScalarDelete(unsigned char flags);
};
}

// FUNCTION: 0x00832C20
Physics::CylindricalJointPrototype* Physics::CylindricalJointPrototype::ScalarDelete(unsigned char flags)
{
    this->CylindricalJointPrototype::~CylindricalJointPrototype();
    if (flags & 1)
        operator delete(this);
    return this;
}
