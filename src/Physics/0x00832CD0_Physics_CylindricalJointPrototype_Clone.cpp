#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
void* __cdecl operator_new(unsigned int size);



namespace Graphics {

}

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    JointPrototype();
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint() = 0;
    virtual void* Clone() = 0;
    void CopyCommonFieldsTo(void* dest);
};

class CylindricalJointPrototype : public Physics::JointPrototype {
public:
    CylindricalJointPrototype();
    CylindricalJointPrototype(const ECBase::ECString& name);
    virtual ~CylindricalJointPrototype();
    virtual void CreateJoint();
    virtual void* Clone();
    int pad0[0x27];
};
}

// FUNCTION: 0x00832CD0
void* Physics::CylindricalJointPrototype::Clone()
{
    Physics::CylindricalJointPrototype* dest = new Physics::CylindricalJointPrototype(L"");
    CopyCommonFieldsTo(dest);
    return dest;
}
