// Candidate for 0x00830D30 Physics::DistanceJointPrototype::GetFlags. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class DistanceJointPrototype {
public:
    int pad0[0x2D];
    unsigned int unkB4;
    unsigned int GetFlags();
};
}

// FUNCTION: 0x00830D30
unsigned int Physics::DistanceJointPrototype::GetFlags()
{
    return unkB4 & 7;
}
