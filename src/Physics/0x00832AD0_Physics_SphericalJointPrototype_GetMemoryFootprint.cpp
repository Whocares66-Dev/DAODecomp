// Candidate for 0x00832AD0 Physics::SphericalJointPrototype::GetMemoryFootprint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class SphericalJointPrototype {
public:
    void GetMemoryFootprint(unsigned int* size, unsigned int* other);
};
}

// FUNCTION: 0x00832AD0
void Physics::SphericalJointPrototype::GetMemoryFootprint(unsigned int* size, unsigned int* other)
{
    *size = 0x110;
    *other = 0;
}
