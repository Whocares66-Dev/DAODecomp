// Candidate for 0x0081E3F0 Physics::PhysicsActor::GetMemoryFootprint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class PhysicsActor {
public:
    void GetMemoryFootprint(int* size, int* extra) const;
private:
    int pad0[0xe];
public:
    int unk38;
};
}

// FUNCTION: 0x0081E3F0
void Physics::PhysicsActor::GetMemoryFootprint(int* size, int* extra) const {
    *size = 0;
    *extra = 0;
    *size = *size + 0xcc;
    *size = *size + unk38 * 2;
}
