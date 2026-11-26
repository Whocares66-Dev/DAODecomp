// Candidate for 0x00830D00 Physics::D6JointPrototype::GetFlags.

namespace Physics {
class D6JointPrototype {
public:
    int pad0[0x1C0 / 4];
    int field_0x1C0;
    unsigned int GetFlags();
};
}

// FUNCTION: 0x00830D00
unsigned int Physics::D6JointPrototype::GetFlags()
{
    int v = field_0x1C0;
    if (v == 1)
        return 1;
    return ((v != 2) - 1) & 2;
}
