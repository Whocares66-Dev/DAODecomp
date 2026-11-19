// Candidate for 0x00830D40 Physics::PulleyJointPrototype::GetFlags. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class PulleyJointPrototype {
public:
    int pad0[0xCC / 4];
    unsigned int flags;
    unsigned int GetFlags() const;
};
}

// FUNCTION: 0x00830D40
unsigned int Physics::PulleyJointPrototype::GetFlags() const {
    return flags & 3;
}
