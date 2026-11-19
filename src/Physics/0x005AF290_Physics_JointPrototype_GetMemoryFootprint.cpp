// Candidate for 0x005AF290 Physics::JointPrototype::GetMemoryFootprint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class JointPrototype {
public:
    void GetMemoryFootprint(unsigned int *size, unsigned int *second);
};
}

// FUNCTION: 0x005AF290
void Physics::JointPrototype::GetMemoryFootprint(unsigned int *size, unsigned int *second)
{
    *size = 0xa0;
    *second = 0;
}
