// Candidate for 0x00830CF0 Physics::SphericalJointPrototype::GetFlags. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class SphericalJointPrototype {
public:
    int pad0[0x3F];
    unsigned int flags;   // +0xFC
    unsigned int GetFlags();
};
}

// FUNCTION: 0x00830CF0
unsigned int Physics::SphericalJointPrototype::GetFlags()
{
    return flags & 0x1f;
}
