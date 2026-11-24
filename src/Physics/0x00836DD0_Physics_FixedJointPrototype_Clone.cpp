#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)



namespace Graphics {

}

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    int pad0[0x27];
    JointPrototype(const ECBase::ECString& name);
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint() = 0;
    virtual JointPrototype* Clone() = 0;
    void CopyCommonFieldsTo(void* dest);
};

class FixedJointPrototype : public JointPrototype {
public:
    FixedJointPrototype(const ECBase::ECString& name) : JointPrototype(name) {}
    FixedJointPrototype();
    virtual ~FixedJointPrototype() {}
    virtual void CreateJoint();
    virtual JointPrototype* Clone();
};
}

namespace Physics {
// FUNCTION: 0x00836DD0
JointPrototype* FixedJointPrototype::Clone()
{
    JointPrototype* result = new FixedJointPrototype(L"");
    CopyCommonFieldsTo(result);
    return result;
}
}
