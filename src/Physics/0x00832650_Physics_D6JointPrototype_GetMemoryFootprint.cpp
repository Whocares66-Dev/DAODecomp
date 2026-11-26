// Candidate for 0x00832650 Physics::D6JointPrototype::GetMemoryFootprint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class D6JointPrototype {
public:
    void GetMemoryFootprint(unsigned int* size, unsigned int* other);
};
}

// FUNCTION: 0x00832650
void Physics::D6JointPrototype::GetMemoryFootprint(unsigned int* size, unsigned int* other)
{
    *size = 0x1d0;
    *other = 0;
}
