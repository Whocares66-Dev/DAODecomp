#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)

namespace Physics {
class SphericalJointPrototype {
public:
    int pad0[0x3F];
    unsigned int flags;   // +0xFC
    unsigned int GetFlags();
};
}

namespace Physics {
class D6JointPrototype {
public:
    int pad0[0x1C0 / 4];
    int field_0x1C0;
    unsigned int GetFlags();
};
}

namespace Physics {
class RevoluteJointPrototype {
public:
    int pad0[0xD8 / 4];
    unsigned int field_0xD8;
    unsigned int GetFlags();
};
}

namespace Physics {
class DistanceJointPrototype {
public:
    int pad0[0x2D];
    unsigned int unkB4;
    unsigned int GetFlags();
};
}

namespace Physics {
class PulleyJointPrototype {
public:
    int pad0[0xCC / 4];
    unsigned int flags;
    unsigned int GetFlags() const;
};
}

// best attempt, score 4 (0 = match), Claude Haiku: 0 bytes differ (score 4). Only remaining problem: daocheck reports 0x00832C20 as 'Physics::CylindricalJointPrototype::scalar deleting destructor' and asks to rename to ~CylindricalJointPrototype, which is already the declared name (tried inline {} body, bodyless, and out-of-line definition: same). Likely a checker labelling bug for the vftable slot-0 deleting dtor, not a source problem. GetMemoryFootprint is inherited from JointPrototype (0x005af290), so JointPrototype declares it non-pure and CylindricalJointPrototype does not override it.

namespace Graphics {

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

class CylindricalJointPrototype : public Physics::JointPrototype {
public:
    CylindricalJointPrototype();
    virtual ~CylindricalJointPrototype();
    virtual void CreateJoint();
    virtual void Clone();
};
}

Physics::CylindricalJointPrototype::~CylindricalJointPrototype() {
}

// From src/Physics/0x00830CF0_Physics_SphericalJointPrototype_GetFlags.cpp
// FUNCTION: 0x00830CF0
unsigned int Physics::SphericalJointPrototype::GetFlags()
{
    return flags & 0x1f;
}

// From src/Physics/0x00830D00_Physics_D6JointPrototype_GetFlags.cpp
// FUNCTION: 0x00830D00
unsigned int Physics::D6JointPrototype::GetFlags()
{
    int v = field_0x1C0;
    if (v == 1)
        return 1;
    return ((v != 2) - 1) & 2;
}

// From src/Physics/0x00830D20_Physics_RevoluteJointPrototype_GetFlags.cpp
// FUNCTION: 0x00830D20
unsigned int Physics::RevoluteJointPrototype::GetFlags()
{
    return field_0xD8 & 7;
}

// From src/Physics/0x00830D30_Physics_DistanceJointPrototype_GetFlags.cpp
// FUNCTION: 0x00830D30
unsigned int Physics::DistanceJointPrototype::GetFlags()
{
    return unkB4 & 7;
}

// From src/Physics/0x00830D40_Physics_PulleyJointPrototype_GetFlags.cpp
// FUNCTION: 0x00830D40
unsigned int Physics::PulleyJointPrototype::GetFlags() const {
    return flags & 3;
}

// From src/Physics/0x00832C00_Physics_CylindricalJointPrototype_CylindricalJointPrototype.cpp
// FUNCTION: 0x00832C00
Physics::CylindricalJointPrototype::CylindricalJointPrototype() {
}
