#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"


namespace Graphics {

}

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    JointPrototype(const ECBase::ECString& name);
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint() = 0;
    virtual JointPrototype* Clone() = 0;
    virtual ~JointPrototype();
    void CopyCommonFieldsTo(void* dest);
    int pad0[(0xa0 - 4) / 4];
};

class PointInPlaneJointPrototype : public Physics::JointPrototype {
public:
    PointInPlaneJointPrototype(const ECBase::ECString& name) : JointPrototype(name) {}
    virtual ~PointInPlaneJointPrototype() {}
    virtual void CreateJoint();
    virtual JointPrototype* Clone();
};
}

// FUNCTION: 0x00836E80
Physics::JointPrototype* Physics::PointInPlaneJointPrototype::Clone()
{
    JointPrototype* n = new PointInPlaneJointPrototype(L"");
    CopyCommonFieldsTo(n);
    return n;
}
