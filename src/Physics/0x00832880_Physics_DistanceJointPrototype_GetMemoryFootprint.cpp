// Candidate for 0x00832880 Physics::DistanceJointPrototype::GetMemoryFootprint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class DistanceJointPrototype {
public:
    void GetMemoryFootprint(unsigned int* size, unsigned int* other);
};
}

// FUNCTION: 0x00832880
void Physics::DistanceJointPrototype::GetMemoryFootprint(unsigned int* size, unsigned int* other)
{
    *size = 0xc0;
    *other = 0;
}
