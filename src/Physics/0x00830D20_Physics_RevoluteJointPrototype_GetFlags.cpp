// Candidate for 0x00830D20 Physics::RevoluteJointPrototype::GetFlags. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class RevoluteJointPrototype {
public:
    int pad0[0xD8 / 4];
    unsigned int field_0xD8;
    unsigned int GetFlags();
};
}

// FUNCTION: 0x00830D20
unsigned int Physics::RevoluteJointPrototype::GetFlags()
{
    return field_0xD8 & 7;
}
