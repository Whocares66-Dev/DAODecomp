// Candidate for 0x00830340 Physics::PhysicsCloth::GetMemoryFootprint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class PhysicsCloth {
public:
    void GetMemoryFootprint(unsigned int* size, unsigned int* other);
};
}

// FUNCTION: 0x00830340
void Physics::PhysicsCloth::GetMemoryFootprint(unsigned int* size, unsigned int* other)
{
    *size = 0;
    *other = 0;
}
