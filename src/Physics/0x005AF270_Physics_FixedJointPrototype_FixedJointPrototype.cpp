// best attempt, score 4 (0 = match), Claude Haiku: 0 bytes differ; score 4 from 1 aux reference: vftable ??_7FixedJointPrototype +0x4 maps to scalar deleting dtor 0x005af2b0, checker wants name ~FixedJointPrototype, which the candidate already declares (virtual ~FixedJointPrototype() {}). Looks like a checker naming quirk for the deleting destructor, not a source issue. Ctor body empty; base JointPrototype ctor 0x832170; GetMemoryFootprint is inherited (not overridden) by FixedJointPrototype, so do not declare it there.
// Candidate for 0x005AF270 Physics::FixedJointPrototype::FixedJointPrototype. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    JointPrototype();
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
};

class FixedJointPrototype : public JointPrototype {
public:
    FixedJointPrototype();
    virtual ~FixedJointPrototype() {}
    virtual void CreateJoint();
    virtual void Clone();
};
}

namespace Physics {
// FUNCTION: 0x005AF270
FixedJointPrototype::FixedJointPrototype()
{
}
}
